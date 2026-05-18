#!/bin/sh
set -eu

# Default ports/fields (can be overridden via env)
: "${TETRIS_SERVER_PORT:=4000}"
: "${TETRIS_HTTP_PORT:=8080}"
: "${TETRIS_SERVER_NAME:=tetris-server}"
: "${TETRIS_LOG_LEVEL:=info}"

mkdir -p /www

cat >/www/info.json <<EOF
{
  "name": "${TETRIS_SERVER_NAME}",
  "tcp_port": ${TETRIS_SERVER_PORT},
  "http_port": ${TETRIS_HTTP_PORT},
  "log_level": "${TETRIS_LOG_LEVEL}"
}
EOF

printf '%s\n' 'ok' >/www/healthz

# Start the (currently placeholder) tetris server.
# It currently loops forever, so we keep it in the background.
/app/tetris_server >/dev/null 2>&1 &
server_pid="$!"

# Serve health/info endpoints so Docker healthchecks and devs can verify liveness.
busybox httpd -f -p "0.0.0.0:${TETRIS_HTTP_PORT}" -h /www &
httpd_pid="$!"

cleanup() {
  kill "$httpd_pid" "$server_pid" 2>/dev/null || true
  wait "$httpd_pid" "$server_pid" 2>/dev/null || true
}
trap cleanup INT TERM

wait "$server_pid"
