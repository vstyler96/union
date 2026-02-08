# =============================================================================
# D-Bus Service Files Installation
# =============================================================================
#
# Install D-Bus service files to enable auto-activation of Union components.
# When a D-Bus message is sent to an unregistered service name (e.g.,
# org.union.Dash), the D-Bus daemon looks up the corresponding .service
# file and starts the binary specified in its Exec= line.
#
# This is used for:
#   - On-demand Dash activation (Super key triggers D-Bus call)
#   - Crash recovery (if a component dies, the next D-Bus call restarts it)
#
# Service files are installed to the system D-Bus services directory
# (typically /usr/share/dbus-1/services/).
# =============================================================================

dbus_services_dir = join_paths(datadir, 'dbus-1', 'services')

install_data(
  'org.union.Panel.service',
  'org.union.Launcher.service',
  'org.union.Dash.service',
  install_dir : dbus_services_dir,
)
