# --- add to custom-motor-controller-fw/hooks/pre-commit, above the final "if [ "$fail" -ne 0 ]" block ---
# New D-FW entry must come with a docs/test_index.md update (library knowledge_sync.md, test_planning.md).
if git diff --cached --no-renames --name-only | grep -qE '^docs/decisions/[^/]+\.md$'; then
  new_entries=$(git diff --cached --no-renames -- docs/decisions \
    | grep -E '^\+#{2,3} D-FW-' || true)
  if [ -n "$new_entries" ]; then
    if [ "${SKIP_TEST_INDEX:-0}" != "1" ] && ! git diff --cached --name-only | grep -qx 'docs/test_index.md'; then
      echo "pre-commit: new D-FW entry but docs/test_index.md is not staged." >&2
      echo "  Update the one-line test row in this commit, or SKIP_TEST_INDEX=1 if the entry is not a test result." >&2
      fail=1
    fi
    echo "reminder: append a line to HumanoidSkillLibrary/04_projects/Custom_Motor_Controller/fw_inbox.md for this entry." >&2
  fi
fi
