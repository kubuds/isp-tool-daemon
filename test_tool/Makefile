SHELL = /bin/bash

# Test tools to build (including template)
# Note: template is built but not installed
TEST_DIRS = bmodel_test template

# Test tools to install (excluding template)
INSTALL_DIRS = bmodel_test

# Installation directory
INSTALL_DIR = $(PWD)/install

.PHONY: all clean $(TEST_DIRS)

all: $(TEST_DIRS)
	@echo "All test tools built successfully"

# Build each test tool
$(TEST_DIRS):
	@echo "Building $@..."
	@$(MAKE) -C $@ all
	@echo "$@ build complete"

# Clean all subdirectories
clean:
	@echo "Cleaning test_tool..."
	@for dir in $(TEST_DIRS); do \
		if [ -d $$dir ]; then \
			echo "Cleaning $$dir..."; \
			$(MAKE) -C $$dir clean; \
		fi; \
	done
	@rm -rf install
	@echo "test_tool clean complete"

# Individual test tool can be built separately
.PHONY: help
help:
	@echo "Usage:"
	@echo "  make           - Build all test tools (including template)"
	@echo "  make clean     - Clean all test tools"
	@echo "  make <dir>     - Build specific test tool"
	@echo ""
	@echo "Test tools to build:"
	@for dir in $(TEST_DIRS); do echo "  - $$dir"; done
	@echo ""
	@echo "Test tools to install:"
	@for dir in $(INSTALL_DIRS); do echo "  - $$dir"; done
	@echo ""
	@echo "Note: template is built but not installed"
