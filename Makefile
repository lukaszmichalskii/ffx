# ffx - developer entry points. `make help` lists targets.
# Logic lives in scripts/; this file only wires variables to them.
SHELL := /bin/bash
.SHELLFLAGS := -eu -o pipefail -c
.DELETE_ON_ERROR:
.DEFAULT_GOAL := help
MAKEFLAGS += --no-print-directory --warn-undefined-variables

# ---- Variables ---------------------------------------------------------------
# WERROR=ON in CI. SANITIZE e.g. address,undefined. CMAKE_ARGS: extra -D flags.
BUILD_DIR     ?= build
INSTALL_DIR   ?= install
BUILD_TYPE    ?= Release
BUILD_TESTING ?= ON
WERROR        ?= OFF
SANITIZE      ?=
COVERAGE      ?= OFF
CMAKE_ARGS    ?=
DESTDIR       ?=
TAG           ?=
GENERATOR     ?= $(shell command -v ninja >/dev/null 2>&1 && echo Ninja)
JOBS          ?= $(shell nproc 2>/dev/null || sysctl -n hw.ncpu 2>/dev/null || echo 2)

# ---- Source lists (tracked files only, third_party excluded) ----------------
EXCLUDE := ':(exclude)third_party'
CPP_FILES   := $(shell git ls-files -- '*.cc' '*.h' $(EXCLUDE) 2>/dev/null || true)
TIDY_FILES  := $(shell git ls-files -- 'test/*.cc' $(EXCLUDE) 2>/dev/null || true)
CMAKE_FILES := $(shell git ls-files -- '*CMakeLists.txt' '*.cmake' $(EXCLUDE) 2>/dev/null || true)

# ---- Tools -------------------------------------------------------------------
CMAKE        ?= cmake
CTEST        ?= ctest
CLANG_FORMAT ?= clang-format
CLANG_TIDY   ?= clang-tidy
CMAKE_FORMAT ?= cmake-format
GCOVR        ?= gcovr

# ---- Backend selection -------------------------------------------------------
# BACKEND=all (CMake defaults) | serial | tbb | omp2 | cuda | hip
BACKEND  ?= all
BACKENDS := serial tbb omp2 cuda hip
opt_serial := FFX_ACC_CPU_B_SEQ_T_SEQ_ENABLED
opt_tbb    := FFX_ACC_CPU_B_TBB_T_SEQ_ENABLED
opt_omp2   := FFX_ACC_CPU_B_OMP2_T_SEQ_ENABLED
opt_cuda   := FFX_ACC_GPU_CUDA_ENABLED
opt_hip    := FFX_ACC_GPU_HIP_ENABLED

$(if $(filter all $(BACKENDS),$(BACKEND)),,$(error BACKEND must be all or one of: $(BACKENDS)))
BACKEND_FLAGS := $(if $(filter-out all,$(BACKEND)),\
  $(foreach b,$(BACKENDS),-D$(opt_$(b))=$(if $(filter $(b),$(BACKEND)),ON,OFF)))

# ---- Configure flags ---------------------------------------------------------
SAN_FLAGS := $(if $(SANITIZE),-fsanitize=$(SANITIZE) -fno-omit-frame-pointer -fno-sanitize-recover=all)
COV_FLAGS := $(if $(filter ON,$(COVERAGE)),--coverage -O0 -g)
CXX_FLAGS := $(strip $(SAN_FLAGS) $(COV_FLAGS))

CONFIGURE_FLAGS := \
	-S . -B "$(BUILD_DIR)" \
	$(if $(GENERATOR),-G "$(GENERATOR)") \
	-DCMAKE_BUILD_TYPE="$(BUILD_TYPE)" \
	-DCMAKE_INSTALL_PREFIX="$(abspath $(INSTALL_DIR))" \
	-DCMAKE_EXPORT_COMPILE_COMMANDS=ON \
	-DCMAKE_COMPILE_WARNING_AS_ERROR="$(WERROR)" \
	-DBUILD_TESTING="$(BUILD_TESTING)" \
	$(if $(CXX_FLAGS),-DCMAKE_CXX_FLAGS="$(CXX_FLAGS)") \
	$(BACKEND_FLAGS) \
	$(CMAKE_ARGS)

.PHONY: help configure build rebuild test install coverage \
        clang-format cmake-format format clang-lint cmake-lint lint tidy \
        ci docker-build docker-login docker-push \
        clean distclean

help: ## Show this help
	@awk 'BEGIN{FS=":.*## "} /^[a-zA-Z_-]+:.*## /{printf "  \033[36m%-16s\033[0m %s\n",$$1,$$2}' $(MAKEFILE_LIST)

# ---- Build / test ------------------------------------------------------------
configure: ## Configure the project
	@"$(CMAKE)" $(CONFIGURE_FLAGS)

build: configure ## Configure and build
	@"$(CMAKE)" --build "$(BUILD_DIR)" --parallel "$(JOBS)"

rebuild: clean build ## Clean, then build

test: ## Run tests (after `make build`)
	@test -d "$(BUILD_DIR)" || { echo "error: run 'make build' first" >&2; exit 1; }
	@"$(CTEST)" --test-dir "$(BUILD_DIR)" --output-on-failure --no-tests=error --parallel "$(JOBS)"

install: build ## Install to INSTALL_DIR (honours DESTDIR)
	@DESTDIR="$(DESTDIR)" "$(CMAKE)" --install "$(BUILD_DIR)"

coverage: ## Build with coverage, run tests, write report
	@$(MAKE) clean BUILD_DIR="$(BUILD_DIR)"
	@$(MAKE) build BUILD_DIR="$(BUILD_DIR)" BACKEND=serial COVERAGE=ON BUILD_TYPE=Debug CMAKE_ARGS='$(CMAKE_ARGS)'
	@$(MAKE) test BUILD_DIR="$(BUILD_DIR)"
	@scripts/coverage.sh "$(BUILD_DIR)"

# ---- Formatting / lint -------------------------------------------------------
clang-format: ## Format C++ sources in place
	@test -z "$(CPP_FILES)" || printf '%s\0' $(CPP_FILES) | xargs -0 -r "$(CLANG_FORMAT)" -i

cmake-format: ## Format CMake files in place
	@test -z "$(CMAKE_FILES)" || printf '%s\0' $(CMAKE_FILES) | xargs -0 -r "$(CMAKE_FORMAT)" -i

format: clang-format cmake-format ## Format everything

clang-lint: ## Check C++ formatting
	@test -z "$(CPP_FILES)" || printf '%s\0' $(CPP_FILES) | xargs -0 -r "$(CLANG_FORMAT)" --dry-run --Werror

cmake-lint: ## Check CMake formatting
	@test -z "$(CMAKE_FILES)" || printf '%s\0' $(CMAKE_FILES) | xargs -0 -r "$(CMAKE_FORMAT)" --check

lint: clang-lint cmake-lint ## Check all formatting (needs only formatters)

tidy: ## Run clang-tidy (needs compile_commands.json from `make configure`)
	@test -f "$(BUILD_DIR)/compile_commands.json" || { \
		echo "error: $(BUILD_DIR)/compile_commands.json not found, run 'make configure' first" >&2; exit 1; }
	@test -z "$(TIDY_FILES)" || printf '%s\0' $(TIDY_FILES) | xargs -0 -r -P "$(JOBS)" -n 1 \
		"$(CLANG_TIDY)" -p "$(BUILD_DIR)" --quiet --warnings-as-errors='*'

ci: ## Strict run
	@$(MAKE) clean
	@$(MAKE) lint
	@$(MAKE) build WERROR=ON
	@$(MAKE) test

# ---- CI image ----------------------------------------------------------------
# Env passed through: GH_OWNER CI_IMAGE CI_TAG CI_PLATFORM CI_DOCKERFILE GHCR_TOKEN
docker-build: ## Build the CI image
	@scripts/docker.sh build

docker-login: ## Log in to ghcr.io (needs GHCR_TOKEN)
	@scripts/docker.sh login

docker-push: ## Build + push, e.g. make docker-push CI_TAG=2
	@scripts/docker.sh push

# ---- Cleanup -----------------------------------------------------------------
clean: ## Remove the build directory
	@rm -rf "$(BUILD_DIR)"

distclean: clean ## Also remove the install directory
	@rm -rf "$(INSTALL_DIR)"