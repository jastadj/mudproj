#!/bin/bash

# build dir
rm -rf build
mkdir build
pushd build

# sockpp
mkdir sockpp
pushd sockpp
cmake ../../thirdparty/sockpp-1.0.0 \
	-DSOCKPP_BUILD_SHARED=OFF \
	-DSOCKPP_BUILD_STATIC=ON \
	-DCMAKE_INSTALL_PREFIX="./install" \
	|| { echo "failed to generate sockpp build files." ; exit 1 ; }
cmake --build . --config RelWithDebInfo --target install \
	|| { echo "failed to build sockpp." ; exit 2 ; }
popd

# app
cmake .. || { echo "failed to generate build files." ; exit 1 ; }
cmake --build . --config RelWithDebInfo || { echo "failed to build." ; exit 2 ; }
popd
