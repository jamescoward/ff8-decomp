#!/usr/bin/env bash
# Say whether a pull request changes nothing but documents, so that build.yml can skip the disc
# check. Prints "true" only when that is certain, and "false" for everything else: a push, a
# checkout that isn't the pull request's merge commit, a list of files that can't be read or is
# empty. The reason goes to stderr.
#
# Documents are Markdown files anywhere and everything in docs/, apart from what tools read or
# write: agent/ (the loop's instructions and state) and docs/port-requests.md.
#
#   bash tools/docs_only.sh <pull request's head commit>     run on a checkout of its merge commit

set -uo pipefail
cd "$(git rev-parse --show-toplevel)" || { echo false; exit 0; }

no() {
    echo "docs_only: $1, so every check runs" >&2
    echo false
    exit 0
}

head=${1:-}
[ -n "$head" ] || no "not a pull request"
[ "$(git rev-parse --verify --quiet 'HEAD^2')" = "$head" ] || no "HEAD isn't the merge of $head"

# Against the merge's first parent, the target branch. --no-renames lists a moved file's old path
# too, so code that moves to a document's name still counts as code.
list=$(mktemp) && trap 'rm -f "$list"' EXIT || no "no temporary file"
git diff --name-only --no-renames -z 'HEAD^1' HEAD -- > "$list" || no "the changed files can't be read"
[ -s "$list" ] || no "no changed files are listed"

while IFS= read -r -d '' path; do
    case "$path" in
        agent/* | docs/port-requests.md) no "$path is read by tools" ;;
        docs/* | *.md) ;;
        *) no "$path isn't a document" ;;
    esac
done < "$list"

echo "docs_only: only documents changed" >&2
echo true
