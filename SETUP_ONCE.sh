#!/usr/bin/env bash
set -e

sudo apt-get update
sudo apt-get install -y \
  libsdl2-dev \
  libsdl2-image-dev \
  libsdl2-mixer-dev \
  libsdl2-net-dev \
  libsdl2-ttf-dev
  