#!/usr/bin/env bash
# Homework points: runs each homework's tests (ctest -L hwNN) and writes a
# table, e.g. "HW 1 (Receipt): 10/10 ✓", "HW 2 (Semester summary): 0/10
# (not done yet)". A homework gets 10 points when all its tests pass. The
# table is shown in the run's Summary and in the log of the "Points" step.
#
# A run for a hand-in tag (hw01 ... hw12) also says whether that homework is
# handed in: all of its tests pass. The "Result" step then turns the run red
# when they don't (tag=failed in $GITHUB_OUTPUT).
#
# On GitHub the Summary is also printed into the log between
# "::group::programuoki summary" and "::endgroup::": the teacher's page on
# programuoki.lt reads it from there (GitHub's API doesn't return a run's
# Summary). This step never turns red.
set -u

homework=(
  "hw01|HW 1 (Receipt)"
  "hw02|HW 2 (Semester summary)"
  "hw03|HW 3 (Exam results)"
  "hw04|HW 4 (Scholarship)"
  "hw05|HW 5 (Fraction)"
  "hw06|HW 6 (Gradebook)"
  "hw07|HW 7 (Gradebook in modules)"
  "hw08|HW 8 (Colors)"
  "hw09|HW 9 (Gradebook with names)"
  "hw10|HW 10 (Gradebook with structs)"
  "hw11|HW 11 (Gradebook with a file)"
  "hw12|HW 12 (Gradebook in dynamic memory)"
)
per_hw=10

summary="${GITHUB_STEP_SUMMARY:-/dev/null}"
output_file="${GITHUB_OUTPUT:-/dev/null}"

# The hand-in tag of this run, if it is one: hw01 ... hw12.
tag=""
if [ "${GITHUB_REF_TYPE:-}" = "tag" ] && [[ "${GITHUB_REF_NAME:-}" =~ ^hw[0-9][0-9]$ ]]; then
  tag="$GITHUB_REF_NAME"
fi
tag_name=""
tag_status=""
tag_ok=0

rows=""
total=0
max=0

for hw in "${homework[@]}"; do
  label="${hw%%|*}"
  name="${hw#*|}"
  max=$((max + per_hw))

  # ^…$: the label exactly (ctest -L is a regular expression).
  output="$(timeout 120 ctest --preset ci -L "^$label\$" 2>&1)"
  # "1 tests failed out of 2", or with every test passing only
  # "100% tests passed out of 2".
  result="$(grep -oE '[0-9]+ tests failed out of [0-9]+|100% tests passed out of [0-9]+' <<<"$output" | tail -n 1)"
  case "$result" in
  100%*) result="0 tests failed out of ${result##* }" ;;
  esac

  ok=0
  if [ -z "$result" ]; then
    points=0
    status="0/$per_hw (the tests could not run)"
    echo "$name: the tests could not run. ctest said:"
    tail -n 8 <<<"$output" | sed 's/^/    /'
  else
    failed="${result%% *}"
    of="${result##* }"
    passed=$((of - failed))
    if [ "$failed" -eq 0 ]; then
      points=$per_hw
      ok=1
      status="$per_hw/$per_hw ✓"
    elif [ "$passed" -eq 0 ]; then
      points=0
      status="0/$per_hw (not done yet)"
    else
      points=0
      status="0/$per_hw (not finished: $passed of $of tests pass)"
    fi
  fi

  if [ "$label" = "$tag" ]; then
    tag_name="$name"
    tag_status="$status"
    tag_ok=$ok
  fi

  total=$((total + points))
  echo "$name: $status"
  rows+="| $name | $status |"$'\n'
done

echo
echo "Total: $total/$max"
echo "0 for homework you haven't done yet is normal."

tmp="$(mktemp)"
{
  if [ -n "$tag" ]; then
    if [ $tag_ok = 1 ]; then
      echo "## $tag handed in: $tag_name, all tests pass ✓"
    elif [ -z "$tag_name" ]; then
      echo "## $tag: there is no such homework"
      echo
      echo "Hand-in tags are hw01 ... hw12. Delete this one:"
      echo "\`git tag -d $tag\` and \`git push origin :refs/tags/$tag\`."
    else
      echo "## $tag NOT handed in: $tag_name, $tag_status"
      echo
      echo "A homework is handed in when all of its tests pass. Why a test failed is"
      echo "in the \"Tests\" step. Fix it, commit, push, then move the tag:"
      echo "\`git tag -f $tag\` and \`git push -f origin $tag\`."
    fi
    echo
  fi
  echo "## Homework"
  echo
  echo "| Homework | Points |"
  echo "|---|---|"
  printf '%s' "$rows"
  echo "| **Total** | **$total/$max** |"
  echo
  echo "0 for homework you haven't done yet is normal: the points appear once all of its tests pass."
} >"$tmp"

cat "$tmp" >>"$summary"
if [ "${GITHUB_ACTIONS:-}" = "true" ]; then
  # Test names come from the repository, so workflow commands are switched
  # off while the summary is printed.
  token="summary-$RANDOM$RANDOM$RANDOM"
  echo "::group::programuoki summary"
  echo "::stop-commands::$token"
  cat "$tmp"
  echo "::$token::"
  echo "::endgroup::"
fi
rm -f "$tmp"

if [ -n "$tag" ] && [ $tag_ok != 1 ]; then
  echo "tag=failed" >>"$output_file"
elif [ -n "$tag" ]; then
  echo "tag=passed" >>"$output_file"
fi
exit 0
