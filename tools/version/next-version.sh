#!/usr/bin/env bash
# Calcula a proxima versao no esquema x.xx.xx a partir da ultima tag
# vX.YY.ZZ e das mensagens de commit desde entao.
#
# Regras de incremento:
#   - "BREAKING CHANGE" no corpo ou cabecalho "tipo!:" -> major
#   - "feat:" -> minor
#   - qualquer outro commit -> patch
#
# Imprime a proxima tag (ex.: v0.01.00). Nao imprime nada quando nao ha
# commits novos desde a ultima tag.
set -euo pipefail

last_tag="$(git describe --tags --abbrev=0 --match 'v[0-9]*' 2>/dev/null || true)"

if [ -z "$last_tag" ]; then
    echo "v0.01.00"
    exit 0
fi

if [ -z "$(git log --format=%H "$last_tag"..HEAD)" ]; then
    exit 0
fi

major=0
minor=0
patch=0

if [[ "$last_tag" =~ ^v([0-9]+)\.([0-9]+)\.([0-9]+)$ ]]; then
    major="${BASH_REMATCH[1]}"
    minor="${BASH_REMATCH[2]}"
    patch="${BASH_REMATCH[3]}"
else
    echo "tag fora do esquema x.xx.xx: $last_tag" >&2
    exit 1
fi

range="$last_tag..HEAD"
bump=patch

if git log --format=%B "$range" | grep -qE '^BREAKING[ -]CHANGE:'; then
    bump=major
elif git log --format=%s "$range" | grep -qE '^[a-zA-Z]+(\([^)]+\))?!:'; then
    bump=major
elif git log --format=%s "$range" | grep -qE '^feat(\([^)]+\))?:'; then
    bump=minor
fi

case "$bump" in
    major) major=$((major + 1)); minor=0; patch=0 ;;
    minor) minor=$((minor + 1)); patch=0 ;;
    patch) patch=$((patch + 1)) ;;
esac

# x.xx.xx: cada componente menor cabe em dois digitos.
if [ "$patch" -gt 99 ]; then
    patch=0
    minor=$((minor + 1))
fi

if [ "$minor" -gt 99 ]; then
    minor=0
    major=$((major + 1))
fi

printf 'v%d.%02d.%02d\n' "$major" "$minor" "$patch"
