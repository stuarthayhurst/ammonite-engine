#!/bin/bash

if ! hash="$(git rev-parse HEAD 2>/dev/null)"; then
  echo "N/A"
  exit
fi

echo "$hash"
