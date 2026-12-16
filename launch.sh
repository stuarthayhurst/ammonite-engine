#!/bin/bash

#Run the graphical demo using the locally built libraries
#  - To run using the system libraries, just execute the binary directly

#Use --valgrind to run the selected target through valgrind (ignored for loop mode)
#  - Set USE_VALGRIND_PATH to use a specific path to the valgrind binary
#Any unrecognised arguments will be passed to the target

if [[ -z $BUILD_DIR ]]; then
  buildDir="build"
else
  buildDir="$BUILD_DIR"
fi

NEW_LD_LIBRARY_PATH="$LD_LIBRARY_PATH:$buildDir:libtangle/build"

target="$buildDir/demo"
targetArgs=()
valgrindRequested="false"

#Match arguments, filtering out arguments handled by launch.sh
for arg in "$@"; do
  case "$arg" in
    --valgrind)
      valgrindRequested="true"
      ;;
    *)
      targetArgs+=("$arg")
      ;;
  esac
done

#Check that the selected target exists
if [[ ! -f "$target" ]]; then
  echo "'$target' doesn't exist, did you forget to build it?" > /dev/stderr
  exit 1
fi

#Check for libtangle
if ! ldconfig -p |grep libtangle.so &> /dev/null; then
  if [[ ! -f "libtangle/build/libtangle.so" ]]; then
    echo "'libtangle.so' couldn't be found, did you forget to build it?" > /dev/stderr
    exit 1
  fi
fi

#Pick a path to valgrind, if requested
USE_VALGRIND_PATH=""
if [[ "$valgrindRequested" == "true" ]]; then
  if [[ "$VALGRIND" != "" ]]; then
    USE_VALGRIND_PATH="$VALGRIND"
  else
    USE_VALGRIND_PATH="valgrind"
  fi
fi

#Run the target, with valgrind if configured to
if [[ "$USE_VALGRIND_PATH" == "" ]]; then
  LD_LIBRARY_PATH="$NEW_LD_LIBRARY_PATH" "$target" "${targetArgs[@]}"
else
  LD_LIBRARY_PATH="$NEW_LD_LIBRARY_PATH" "$USE_VALGRIND_PATH" --leak-check=full "$target" "${targetArgs[@]}"
fi
