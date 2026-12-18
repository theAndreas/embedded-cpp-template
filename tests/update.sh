#!/bin/bash
#
# Copyright 2026 Andreas Burnickl
# SPDX-License-Identifier: GPL-3.0-or-later
#
# Takes a project made from a release of the template, with changes of its own where a project
# makes them, to the template as its working tree is, with `copier update`: what every project
# made from the template meets on its next update. tests/check.sh makes a project anew and so
# never sees an update. This fails where the update leaves a conflict, loses a change of the
# project's, does not write a file of the project's that a project made now has, leaves a file of
# the template otherwise than a project made now has it, with the same changes, or where the
# project's checks fail afterwards: a file of the template that relies on something new in a file
# of the project's, which an update never writes.
#
# Usage:
#   tests/update.sh [--keep] [--from REF] [--no-arduino | --firmware] [--platformio] [CHECK...]
#
# REF is the version the project is made from, the last tag at or before HEAD if none is given.
# CHECK is a target of the project's Makefile, run on the updated project; lint and tests if none
# is given. --no-arduino, --firmware and --platformio choose the kind of project, as for
# tests/check.sh. With --keep the two projects are left in build/update/ for a look: the updated
# one in updated/, the one made now in new/; else they are removed. A folder of its own, beside
# tests/check.sh's build/Demo, so that one run of each can go at once; two runs of this script
# cannot, as they share it.

set -euo pipefail

TEMPLATE_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
readonly TEMPLATE_DIR
readonly DEFAULT_CHECKS=(lint tests)
# copier from PyPI through uvx, at the version tests/check.sh takes.
readonly COPIER="copier==9.19.1"
# Global, as the trap that removes it runs after main() has returned. Each project lies in a
# folder named after the project, as cpplint takes the header guards from the folder.
readonly WORK_DIR="${TEMPLATE_DIR}/build/update"
readonly UPDATED_DIR="${WORK_DIR}/updated/Demo"
readonly NEW_DIR="${WORK_DIR}/new/Demo"
# The paths that are the project's, from copier.yml, which main() reads: the files of
# _skip_if_exists, which an update writes only where they do not exist, and the folders of the
# skeleton, which an update leaves out.
PROJECT_FILES=()
SKELETON_DIRS=()

err() {
  echo "$*" >&2
}

# What a project changes of its own, where the template and AGENTS.md say it goes: a line at the
# end of each file of the project's that takes a comment with # and every project has, so not
# library.properties, which only an Arduino library has, nor library.json, which takes no
# comment; a note at the end of AGENTS.md; an exception at the end of the list of checks in
# .clang-tidy and an option at the end of its CheckOptions, as its head comment asks; and a
# workflow of its own. The same text in the updated project and in the one made now, so that a
# file of the template differs between the two only where the update went wrong.
readonly OWN_LINE="# A line of the project's own."
readonly OWN_LINE_FILES=(README.md CMakeLists.txt tools/project.sh tools/project.mk
  .devcontainer/apt-packages.txt)
readonly OWN_NOTE="- F-3: the files keep their names, as a program includes them by these."
readonly OWN_EXCEPTION="  -readability-magic-numbers"
readonly OWN_OPTION="  house-bitwise-in-bit-class.BitClasses: 'Bit;Flags'"
readonly OWN_WORKFLOW_PATH=".github/workflows/project.yml"
OWN_WORKFLOW=""
read -r -d '' OWN_WORKFLOW << 'EOF' || true
# A workflow of the project's own, which an update leaves alone.
name: Project

on:
  workflow_dispatch:

permissions:
  contents: read

jobs:
  hello:
    runs-on: ubuntu-26.04
    steps:
      - run: echo "A job of the project's own."
EOF
readonly OWN_WORKFLOW

# Makes the changes of the project's in the folder it runs in, and fails where one did not take,
# as where .clang-tidy is laid out otherwise than the edit expects. The exception goes after the
# last entry of `Checks:`, which then takes a comma, as a project's edit does: where the template
# changes the end of the list, the update meets the project's edit there.
change_as_a_project() {
  local file
  for file in "${OWN_LINE_FILES[@]}"; do
    echo "${OWN_LINE}" >> "${file}"
  done
  echo "${OWN_NOTE}" >> AGENTS.md
  awk -v exception="${OWN_EXCEPTION}" -v option="${OWN_OPTION}" '
    function close_block() {
      if (last != "") {
        print (block == "Checks") ? last "," : last
        print (block == "Checks") ? exception : option
      }
      block = ""
      last = ""
    }
    block != "" && /^  / { if (last != "") print last; last = $0; next }
    block != "" { close_block() }
    /^Checks:[ \t]*>[ \t]*$/ { block = "Checks"; print; next }
    /^CheckOptions:[ \t]*$/ { block = "CheckOptions"; print; next }
    { print }
    END { if (block != "") close_block() }
  ' .clang-tidy > .clang-tidy.new
  mv .clang-tidy.new .clang-tidy
  echo "${OWN_WORKFLOW}" > "${OWN_WORKFLOW_PATH}"
  if ! grep -qxF -- "${OWN_EXCEPTION}" .clang-tidy ||
    ! grep -qxF -- "${OWN_OPTION}" .clang-tidy; then
    err "The changes of the project's did not take in ${PWD}/.clang-tidy: is it laid out anew?"
    return 1
  fi
}

# The entries of copier.yml, a line each: `file <path>` for _skip_if_exists, `dir <path>` for a
# folder of the skeleton, which _exclude leaves out on an update; the path as copier.yml writes it.
read_project_paths() {
  awk '
    /^_skip_if_exists:/ { in_list = 1; next }
    in_list && /^  - / { sub(/^  - /, ""); print "file " $0; next }
    in_list { in_list = 0 }
    /_copier_operation == .update./ { sub(/.*%[}]\//, "/"); sub(/[{]%.*/, ""); print "dir " $0 }
  ' "${TEMPLATE_DIR}/copier.yml"
}

# Fills PROJECT_FILES and SKELETON_DIRS; fails on an entry this script would not match, one
# without the leading / or with a pattern, rather than leave it out of the comparison.
set_project_paths() {
  local entries
  entries="$(read_project_paths)"
  local kind
  local path
  while read -r kind path; do
    if [[ -z "${kind}" ]]; then
      continue
    fi
    if [[ "${path}" != /* || "${path}" == *[*?[]* ]]; then
      err "copier.yml has an entry this script cannot match, not a path from /: ${path}"
      return 1
    fi
    if [[ "${kind}" == file ]]; then
      PROJECT_FILES+=("${path#/}")
    else
      SKELETON_DIRS+=("${path#/}")
    fi
  done <<< "${entries}"
  if ((${#PROJECT_FILES[@]} == 0 || ${#SKELETON_DIRS[@]} == 0)); then
    err "Found no paths of the project's in copier.yml: _skip_if_exists or _exclude has changed."
    return 1
  fi
}

is_project_file() {
  local path
  for path in "${PROJECT_FILES[@]}"; do
    if [[ "$1" == "${path}" ]]; then
      return 0
    fi
  done
  return 1
}

is_in_skeleton() {
  local path
  for path in "${SKELETON_DIRS[@]}"; do
    if [[ "$1" == "${path}" || "$1" == "${path}/"* ]]; then
      return 0
    fi
  done
  return 1
}

# Both files executable, or neither.
same_mode() {
  [[ -x "$1" && -x "$2" ]] || [[ ! -x "$1" && ! -x "$2" ]]
}

list_files() {
  (cd "$1" && find . \( -type f -o -type l \) -not -path './.git/*' | sed 's|^\./||' |
    LC_ALL=C sort)
}

# One file of the template in both projects alike: a link to the same target, or the same
# content and executable alike. Without _commit of .copier-answers.yml: of a working tree with
# changes, copier commits them anew on every run, each time under another hash.
same_file() {
  local updated="${UPDATED_DIR}/$1"
  local new="${NEW_DIR}/$1"
  if [[ -L "${updated}" || -L "${new}" ]]; then
    local updated_target=""
    local new_target=""
    updated_target="$(readlink "${updated}")" || return 1
    new_target="$(readlink "${new}")" || return 1
    [[ "${updated_target}" == "${new_target}" ]]
  elif ! same_mode "${updated}" "${new}"; then
    return 1
  elif [[ "$1" == .copier-answers.yml ]]; then
    diff -q <(grep -v '^_commit:' "${new}" || true) <(grep -v '^_commit:' "${updated}" || true) \
      > /dev/null
  else
    cmp -s "${updated}" "${new}"
  fi
}

# Every file of the template in the updated project as in the one made now: none missing, none
# left over, none otherwise. Of the project's files only that each one a project made now has is
# there; their content is the project's. The skeleton is left out.
compare_with_new() {
  local updated_files
  local new_files
  local files
  updated_files="$(list_files "${UPDATED_DIR}")"
  new_files="$(list_files "${NEW_DIR}")"
  files="$(printf '%s\n%s\n' "${updated_files}" "${new_files}" | LC_ALL=C sort -u)"
  local file
  local problems=0
  while IFS= read -r file; do
    if is_in_skeleton "${file}"; then
      continue
    fi
    if [[ ! -e "${UPDATED_DIR}/${file}" && ! -L "${UPDATED_DIR}/${file}" ]]; then
      err "The update did not write ${file}, which a project made now has."
      problems=1
    elif is_project_file "${file}"; then
      continue
    elif [[ ! -e "${NEW_DIR}/${file}" && ! -L "${NEW_DIR}/${file}" ]]; then
      err "The update left ${file}, which a project made now does not have."
      problems=1
    elif ! same_file "${file}"; then
      err "The update left ${file} otherwise than a project made now has it:"
      if ! same_mode "${NEW_DIR}/${file}" "${UPDATED_DIR}/${file}"; then
        err "  executable in one project, not in the other"
      fi
      diff -u "${NEW_DIR}/${file}" "${UPDATED_DIR}/${file}" >&2 || true
      problems=1
    fi
  done <<< "${files}"
  return "${problems}"
}

commit() {
  git add --all
  git -c user.name=template -c user.email=template@localhost commit --quiet --allow-empty \
    --message "$1"
}

main() {
  local keep=0
  local from=""
  local arduino=true
  local kind=library
  local platformio=false
  while [[ "${1:-}" == --* ]]; do
    case "$1" in
      --keep) keep=1 ;;
      --from)
        from="${2:?--from needs a version}"
        shift
        ;;
      --no-arduino) arduino=false ;;
      --firmware)
        kind=firmware
        arduino=false
        ;;
      --platformio) platformio=true ;;
      *)
        err "Usage: $0 [--keep] [--from REF] [--no-arduino | --firmware] [--platformio] [CHECK...]"
        exit 2
        ;;
    esac
    shift
  done
  if [[ "${platformio}" == true && "${kind}" == library && "${arduino}" != true ]]; then
    err "--platformio is for an Arduino library or, with --firmware, a firmware."
    exit 2
  fi
  local checks=("$@")
  if ((${#checks[@]} == 0)); then
    checks=("${DEFAULT_CHECKS[@]}")
  fi
  if [[ -z "${from}" ]] &&
    ! from="$(git -C "${TEMPLATE_DIR}" describe --tags --abbrev=0 HEAD 2> /dev/null)"; then
    err "No tag at or before HEAD: fetch the tags (a clone with its history), or give --from."
    exit 2
  fi
  set_project_paths
  local data=(--data project_name=Demo --data "kind=${kind}" --data "platformio=${platformio}"
    --data "arduino=${arduino}"
    --data "description=A library made from the template, to check an update."
    --data "url=https://github.com/theAndreas/embedded-cpp-template")

  rm -rf "${WORK_DIR}"
  mkdir -p "$(dirname "${UPDATED_DIR}")" "$(dirname "${NEW_DIR}")"
  if ((!keep)); then
    trap 'rm -rf "${WORK_DIR}"' EXIT
  fi

  echo "=== A project made from ${from}, with changes of its own"
  uvx "${COPIER}" copy --quiet --defaults --vcs-ref "${from}" "${data[@]}" \
    "${TEMPLATE_DIR}" "${UPDATED_DIR}"
  cd "${UPDATED_DIR}"
  git init --quiet
  commit "Demo: from the template ${from}"
  change_as_a_project
  commit "Demo: changes of its own"

  echo "=== Updated to the working tree"
  uvx "${COPIER}" update --quiet --defaults --vcs-ref HEAD
  local failed=()
  local markers
  local rejects
  markers="$(grep -rlE --exclude-dir=.git '^(<<<<<<<|>>>>>>>)( |$)' . || true)"
  rejects="$(find . -name '*.rej' -not -path './.git/*')"
  if [[ -n "${markers}${rejects}" ]]; then
    err "The update left a conflict in:"
    err "${markers}"
    err "${rejects}"
    failed+=("conflict")
  fi
  local file
  for file in "${OWN_LINE_FILES[@]}"; do
    if ! grep -qxF -- "${OWN_LINE}" "${file}"; then
      err "The update lost the line of the project's own in ${file}."
      failed+=("own-line")
    fi
  done

  echo "=== Against a project made now, with the same changes"
  uvx "${COPIER}" copy --quiet --defaults --vcs-ref HEAD "${data[@]}" \
    "${TEMPLATE_DIR}" "${NEW_DIR}"
  (cd "${NEW_DIR}" && change_as_a_project)
  if ! compare_with_new; then
    failed+=("compare")
  fi

  # The checks commit nothing, but they list the project's files with git, as CI does in a
  # clone: the update's changes committed first.
  commit "Demo: updated"
  local check
  for check in "${checks[@]}"; do
    echo "=== ${check}"
    if ! STRICT=1 make "${check}"; then
      failed+=("${check}")
    fi
  done

  if ((${#failed[@]} > 0)); then
    err "Failed: ${failed[*]}"
    exit 1
  fi
  echo "The update from ${from} passed: ${checks[*]}."
}

main "$@"
