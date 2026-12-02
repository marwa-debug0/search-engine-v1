# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file LICENSE.rst or https://cmake.org/licensing for details.

cmake_minimum_required(VERSION ${CMAKE_VERSION}) # this file comes with cmake

# If CMAKE_DISABLE_SOURCE_CHANGES is set to true and the source directory is an
# existing directory in our source tree, calling file(MAKE_DIRECTORY) on it
# would cause a fatal error, even though it would be a no-op.
if(NOT EXISTS "/Users/marwa/Desktop/Marz ⋆˚꩜｡/search_engine_v0/build-release/_deps/rapidcheck-src")
  file(MAKE_DIRECTORY "/Users/marwa/Desktop/Marz ⋆˚꩜｡/search_engine_v0/build-release/_deps/rapidcheck-src")
endif()
file(MAKE_DIRECTORY
  "/Users/marwa/Desktop/Marz ⋆˚꩜｡/search_engine_v0/build-release/_deps/rapidcheck-build"
  "/Users/marwa/Desktop/Marz ⋆˚꩜｡/search_engine_v0/build-release/_deps/rapidcheck-subbuild/rapidcheck-populate-prefix"
  "/Users/marwa/Desktop/Marz ⋆˚꩜｡/search_engine_v0/build-release/_deps/rapidcheck-subbuild/rapidcheck-populate-prefix/tmp"
  "/Users/marwa/Desktop/Marz ⋆˚꩜｡/search_engine_v0/build-release/_deps/rapidcheck-subbuild/rapidcheck-populate-prefix/src/rapidcheck-populate-stamp"
  "/Users/marwa/Desktop/Marz ⋆˚꩜｡/search_engine_v0/build-release/_deps/rapidcheck-subbuild/rapidcheck-populate-prefix/src"
  "/Users/marwa/Desktop/Marz ⋆˚꩜｡/search_engine_v0/build-release/_deps/rapidcheck-subbuild/rapidcheck-populate-prefix/src/rapidcheck-populate-stamp"
)

set(configSubDirs )
foreach(subDir IN LISTS configSubDirs)
    file(MAKE_DIRECTORY "/Users/marwa/Desktop/Marz ⋆˚꩜｡/search_engine_v0/build-release/_deps/rapidcheck-subbuild/rapidcheck-populate-prefix/src/rapidcheck-populate-stamp/${subDir}")
endforeach()
if(cfgdir)
  file(MAKE_DIRECTORY "/Users/marwa/Desktop/Marz ⋆˚꩜｡/search_engine_v0/build-release/_deps/rapidcheck-subbuild/rapidcheck-populate-prefix/src/rapidcheck-populate-stamp${cfgdir}") # cfgdir has leading slash
endif()
