FROM ubuntu:24.04@sha256:b70dd3c4c01054b2d52f59986b17a9b070612a0a8eee1bc8a8dde885bd120e18
ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y --no-install-recommends \
      ca-certificates \
      git \
      make \
      ninja-build \
      ccache \
      python3-venv \
      g++ \
      clang \
      clang-format \
      clang-tidy \
      libomp-dev \
      libtbb-dev \
      libgtest-dev \
      libboost-atomic-dev \
    && rm -rf /var/lib/apt/lists/*

RUN python3 -m venv /opt/venv \
    && /opt/venv/bin/pip install --no-cache-dir \
         "cmake==4.5.1" \
         "cmakelang==0.6.13" \
         "pyyaml==6.0.5" \
         "gcovr==8.9"
ENV PATH=/opt/venv/bin:$PATH

RUN git config --system --add safe.directory '*'

ENV CCACHE_DIR=/root/.cache/ccache

ARG VCS_REF=unknown
ARG BUILD_DATE=unknown
ARG IMAGE_SOURCE=""
LABEL org.opencontainers.image.title="ffx image" \
      org.opencontainers.image.description="Toolchain image for building, linting and testing ffx" \
      org.opencontainers.image.licenses="Apache-2.0" \
      org.opencontainers.image.source="$IMAGE_SOURCE" \
      org.opencontainers.image.revision="$VCS_REF" \
      org.opencontainers.image.created="$BUILD_DATE"

WORKDIR /work