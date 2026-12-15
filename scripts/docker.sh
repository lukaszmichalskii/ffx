#!/usr/bin/env bash
# Usage: scripts/docker.sh <build|login|push> [args...]
# Env:   GH_OWNER CI_IMAGE CI_TAG CI_PLATFORM CI_DOCKERFILE GHCR_TOKEN
set -euo pipefail
cd "$(dirname "$0")/.."

owner=${GH_OWNER:-$(git remote get-url origin 2>/dev/null |
  sed -E 's#.*github.com[:/]([^/]+)/.*#\1#' | tr 'A-Z' 'a-z' || true)}
image=${CI_IMAGE:-ghcr.io/${owner}/ffx}
tag=${CI_TAG:-dev}
platform=${CI_PLATFORM:-linux/amd64}
dockerfile=${CI_DOCKERFILE:-Dockerfile}

need_owner() { [[ -n $owner ]] || { echo "error: cannot derive GH_OWNER, set it" >&2; exit 1; }; }

cmd=${1:-}; shift || true
case $cmd in
  build)
    # --provenance=false --sbom=false: GitHub Actions' `container:` job feature
    # cannot resolve the attestation manifest (platform unknown/unknown) that
    # BuildKit attaches by default, and fails `docker create` with
    # "invalid reference format" against an otherwise valid image.
    docker build --platform "$platform" --provenance=false --sbom=false \
      --build-arg "VCS_REF=$(git rev-parse HEAD 2>/dev/null || echo unknown)" \
      --build-arg "BUILD_DATE=$(date -u +%Y-%m-%dT%H:%M:%SZ)" \
      ${owner:+--build-arg "IMAGE_SOURCE=https://github.com/$owner/ffx"} \
      -t "$image:$tag" \
      -f "$dockerfile" "$(dirname "$dockerfile")" ;;
  login)
    need_owner
    [[ -n ${GHCR_TOKEN:-} ]] || { echo "error: export GHCR_TOKEN first" >&2; exit 1; }
    printf '%s' "$GHCR_TOKEN" | docker login ghcr.io -u "$owner" --password-stdin ;;
  push)
    need_owner
    [[ $tag != dev ]] || { echo "error: set CI_TAG (not dev) to push" >&2; exit 1; }
    "$0" build
    docker push "$image:$tag"
    docker tag "$image:$tag" "$image:latest"
    docker push "$image:latest" ;;
esac