#!/bin/bash
set -euo pipefail

repo=$(git -C "$(dirname "$0")" rev-parse --show-toplevel)
csv="$repo/docs/metrics.csv"
header="commit,date,files,lines,code_lines,text_bytes,binary_bytes,subject"
work="${METRICS_WORKDIR:-${TMPDIR:-/tmp}/myterminal-metrics}"

source_files() {
	git -C "$1" ls-files -- '*.h' '*.hpp' '*.cpp' '*.cc' ':!misc/*' ':!verification/*'
}

count_lines() {
	local tree=$1 files lines code
	files=$(source_files "$tree" | wc -l | tr -d ' ')
	if [ "$files" -eq 0 ]; then
		echo "0,0,0"
		return
	fi
	lines=$(cd "$tree" && source_files . | tr '\n' '\0' | xargs -0 cat | wc -l | tr -d ' ')
	code=$(cd "$tree" && source_files . | tr '\n' '\0' | xargs -0 cat | grep -cv '^[[:space:]]*$' || true)
	echo "$files,$lines,$code"
}

binary_size() {
	local tree=$1 build=$2 binary
	if [ ! -f "$tree/CMakeLists.txt" ]; then
		echo ","
		return
	fi
	rm -rf "$build"
	if ! cmake -S "$tree" -B "$build" -DCMAKE_BUILD_TYPE=Release >/dev/null 2>&1 ||
		! cmake --build "$build" -j "$(sysctl -n hw.ncpu)" >/dev/null 2>&1; then
		echo ","
		return
	fi
	binary="$build/myterminal"
	if [ ! -f "$binary" ]; then
		echo ","
		return
	fi
	echo "$(size -m "$binary" | awk '/Section __text:/ { print $3; exit }'),$(stat -f%z "$binary")"
}

measure() {
	local commit=$1 date subject
	git -C "$work/tree" checkout --quiet --force --detach "$commit"
	git -C "$work/tree" clean --quiet -fdx
	date=$(git -C "$repo" show -s --format=%cs "$commit")
	subject=$(git -C "$repo" show -s --format=%s "$commit" | tr -d ',"')
	echo "$(git -C "$repo" rev-parse --short "$commit"),$date,$(count_lines "$work/tree"),$(binary_size "$work/tree" "$work/build"),$subject"
}

measure_worktree() {
	echo "$header"
	echo "worktree,$(date +%F),$(count_lines "$repo"),$(binary_size "$repo" "$work/build-worktree"),uncommitted"
}

update_history() {
	[ -f "$csv" ] || echo "$header" > "$csv"
	if [ ! -d "$work/tree" ]; then
		mkdir -p "$work"
		git -C "$repo" worktree add --quiet --detach "$work/tree" HEAD
	fi
	local commit short added=0
	for commit in $(git -C "$repo" rev-list --first-parent --reverse HEAD); do
		short=$(git -C "$repo" rev-parse --short "$commit")
		if grep -q "^$short," "$csv"; then
			continue
		fi
		measure "$commit" | tee -a "$csv"
		added=$((added + 1))
	done
	git -C "$repo" worktree remove --force "$work/tree"
	echo "$added commit(s) added to ${csv#"$repo"/}" >&2
}

case "${1:-}" in
"") update_history ;;
--worktree) measure_worktree ;;
*)
	echo "usage: tools/metrics.sh [--worktree]" >&2
	exit 2
	;;
esac
