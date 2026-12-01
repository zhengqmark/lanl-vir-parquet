# Copyright (c) 2026 Triad National Security, LLC, as operator of Los Alamos
# National Laboratory with the U.S. Department of Energy/National Nuclear
# Security Administration. All Rights Reserved.
#
# Permission is hereby granted, free of charge, to any person obtaining a copy
# of this software and associated documentation files (the "Software"), to deal
# with the Software without restriction, including without limitation the
# rights to use, copy, modify, merge, publish, distribute, sublicense, and/or
# sell copies of the Software, and to permit persons to whom the Software is
# furnished to do so, subject to the following conditions:
#
# 1. Redistributions of source code must retain the above copyright notice,
#    this list of conditions and the following disclaimer.
# 2. Redistributions in binary form must reproduce the above copyright notice,
#    this list of conditions and the following disclaimer in the documentation
#    and/or other materials provided with the distribution.
# 3. Neither the name of TRIAD, Los Alamos National Laboratory, LANL, the
#    U.S. Government, nor the names of its contributors may be used to endorse
#    or promote products derived from this software without specific prior
#    written permission.
#
# THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS "AS IS" AND ANY EXPRESS OR
# IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF
# MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO
# EVENT SHALL THE COPYRIGHT HOLDERS OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT,
# INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
# (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
# LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND
# ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
# (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
# SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.

# VTK requires CMake 3.12 in order to reliably be used.
# CMake 3.8 is required for recognizing the cxx_std_17 used by Apache Arrow
cmake_minimum_required(VERSION 3.12)
project(vtkxml0 C CXX)

set(CMAKE_CXX_STANDARD 17)
find_package(PkgConfig REQUIRED)
pkg_check_modules(fuse3 REQUIRED IMPORTED_TARGET fuse3)
find_package(Parquet CONFIG REQUIRED)
find_package(VTK COMPONENTS
        CommonCore
        CommonDataModel
        IOCore
        IOXML
)
if (NOT VTK_FOUND)
    message(FATAL_ERROR "Unable to locate VTK")
endif ()

add_executable(fuse_main fuse_main.c c.cc parser.cc
        vfs.cc fmap.cc arr.cc base64.cc gen-cpp/parquet_types.cpp)
target_link_libraries(fuse_main PRIVATE ${VTK_LIBRARIES} thrift::thrift
        PkgConfig::fuse3)
vtk_module_autoinit(TARGETS fuse_main
        MODULES ${VTK_LIBRARIES}
)

add_executable(bench bench.c c.cc parser.cc
        vfs.cc fmap.cc arr.cc base64.cc gen-cpp/parquet_types.cpp)
target_link_libraries(bench PRIVATE ${VTK_LIBRARIES} thrift::thrift
        PkgConfig::fuse3)
vtk_module_autoinit(TARGETS bench
        MODULES ${VTK_LIBRARIES}
)

add_executable(arrow_pipeline arrow_pipeline.cc)
target_link_libraries(arrow_pipeline PRIVATE Parquet::parquet_shared)

add_executable(vtk_pipeline vtk_pipeline.cc)
target_link_libraries(vtk_pipeline PRIVATE ${VTK_LIBRARIES})
vtk_module_autoinit(TARGETS vtk_pipeline
        MODULES ${VTK_LIBRARIES}
)
