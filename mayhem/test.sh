#!/usr/bin/env bash
#
# mayhem/test.sh — run upstream's CPU unit tests (built by mayhem/build.sh with normal flags).
# Each upstream test binary prints a fixed success line only after all of its assertions passed;
# a test counts as passed only if it exits 0 AND prints that line. The Jinja engine is also checked
# against known render outputs through the test binary's --render mode (what upstream's
# test_chat_templates.py drives).
set -uo pipefail
[ -n "${SOURCE_DATE_EPOCH:-}" ] || unset SOURCE_DATE_EPOCH
: "${SRC:=/mayhem}"
cd "$SRC"
BIN="$SRC/mayhem/build-test/bin"

emit_ctrf() {
  local tool="$1" passed="$2" failed="$3" skipped="${4:-0}" pending="${5:-0}" other="${6:-0}"
  local tests=$(( passed + failed + skipped + pending + other ))
  cat > "${CTRF_REPORT:-$SRC/ctrf-report.json}" <<JSON
{
  "results": {
    "tool": { "name": "$tool" },
    "summary": {
      "tests": $tests,
      "passed": $passed,
      "failed": $failed,
      "pending": $pending,
      "skipped": $skipped,
      "other": $other
    }
  }
}
JSON
  printf 'CTRF {"results":{"tool":{"name":"%s"},"summary":{"tests":%d,"passed":%d,"failed":%d,"pending":%d,"skipped":%d,"other":%d}}}\n' \
    "$tool" "$tests" "$passed" "$failed" "$pending" "$skipped" "$other"
  [ "$failed" -eq 0 ]
}

passed=0; failed=0
check() { # check <name> <expected exact output line> <cmd...>
  local name="$1" want="$2"; shift 2
  local out rc
  out=$("$@" 2>&1); rc=$?
  if [ "$rc" -eq 0 ] && { [ -z "$want" ] || grep -qxF -- "$want" <<<"$out"; }; then
    echo "PASS $name"; passed=$((passed+1))
  else
    echo "FAIL $name (rc=$rc)"; printf '%s\n' "$out" | tail -20; failed=$((failed+1))
  fi
}

for b in test_jinja test_json_schema test_regex_choice test_grammar test_tool_streaming test_reader \
         test_prompt_input test_media_decode; do
  [ -x "$BIN/$b" ] || { echo "missing $BIN/$b — mayhem/build.sh did not build it" >&2; exit 1; }
done

check json_schema  "JSON/schema CPU contracts passed" "$BIN/test_json_schema"
check regex_choice "choice/regex contracts passed" "$BIN/test_regex_choice"
check grammar      "grammar: literals, recursion, Unicode, repetition, EOS, transactions, framing passed" "$BIN/test_grammar"
check tool_streaming "ok" "$BIN/test_tool_streaming"
check artifact_reader "artifact reader and binding checks passed" "$BIN/test_reader"
check prompt_input "ok" "$BIN/test_prompt_input"
check media_decode "ok" "$BIN/test_media_decode"
# test_jinja's own suite prints nothing on success (failures go to stderr + exit code), so it is
# paired with known-answer renders through the same binary.
check jinja_suite "" "$BIN/test_jinja"
render() { printf '%s\n' "$1" | "$BIN/test_jinja" --render; }
check jinja_render_arith '{"text":"7","ok":true}' render '{"source":"{{ 1 + 2 * 3 }}","context":{}}'
check jinja_render_loop '{"text":"user:hi|assistant:yo|","ok":true}' render \
  '{"source":"{% for m in messages %}{{ m.role }}:{{ m.content }}|{% endfor %}","context":{"messages":[{"role":"user","content":"hi"},{"role":"assistant","content":"yo"}]}}'
check jinja_render_filter '{"text":"HELLO-3","ok":true}' render '{"source":"{{ name | upper }}-{{ items | length }}","context":{"name":"hello","items":[1,2,3]}}'

emit_ctrf "ninfer-cpu-tests" "$passed" "$failed" 0
