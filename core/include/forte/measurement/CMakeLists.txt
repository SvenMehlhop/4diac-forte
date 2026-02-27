################################################################################
# Copyright (c) 2010-2014 fortiss, TU Wien ACIN and Profactor GmbH.
#
# This program and the accompanying materials are made available under the
# terms of the Eclipse Public License 2.0 which is available at
# http://www.eclipse.org/legal/epl-2.0.
#
# SPDX-License-Identifier: EPL-2.0
#
# Contributors:
#     Sven Mehlhop
#      - add Measurment infrastructure
################################################################################
  


target_sources(forte-core PRIVATE
    time_measurements.cpp
)

target_sources(forte-core PUBLIC
        FILE_SET HEADERS
        FILES
        time_measurements.h
)

target_include_directories(forte-core PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/..
)

