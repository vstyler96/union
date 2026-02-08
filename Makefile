# Union Desktop - Development Makefile
# Convenience wrapper around Meson/Ninja build commands.
#
# Usage:
#   make build       - Configure (if needed) and compile
#   make run         - Build and run the panel
#   make run-panel   - Build and run union-panel
#   make run-launcher - Build and run union-launcher
#   make run-dash    - Build and run union-dash
#   make run-all     - Build and run all components
#   make clean       - Remove build directory
#   make reconfigure - Wipe and reconfigure from scratch
#   make install     - Install to prefix (default /usr/local)

BUILDDIR := builddir

.PHONY: build run run-panel run-launcher run-dash run-all clean reconfigure install setup

# Configure + compile
build: setup
	ninja -C $(BUILDDIR)

# Setup builddir if it doesn't exist
setup:
	@if [ ! -f $(BUILDDIR)/build.ninja ]; then \
		meson setup $(BUILDDIR); \
	fi

# Default run target launches the panel
run: run-panel

run-panel: build
	./$(BUILDDIR)/panel/union-panel

run-launcher: build
	./$(BUILDDIR)/launcher/union-launcher

run-dash: build
	./$(BUILDDIR)/dash/union-dash

run-all: build
	./$(BUILDDIR)/panel/union-panel &
	./$(BUILDDIR)/launcher/union-launcher &
	./$(BUILDDIR)/dash/union-dash &
	@echo "All components started. Press Ctrl+C or kill PIDs to stop."
	@wait

clean:
	rm -rf $(BUILDDIR)

reconfigure:
	meson setup $(BUILDDIR) --wipe

install: build
	meson install -C $(BUILDDIR)
