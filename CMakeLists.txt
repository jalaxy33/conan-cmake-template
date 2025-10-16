cmake_minimum_required(VERSION 3.15)
project(try-conan VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)

# ============================================
# Conan configuration
# ============================================

# Function to setup Conan dependencies
# Advanced usage examples:
# setup_conan(FORCE_INSTALL)  # Force reinstall dependencies
# setup_conan(BUILD_TYPE Debug)  # Specify build type
# setup_conan(PROFILE default)  # Specify profile
# setup_conan(OUTPUT_FOLDER ${CMAKE_BINARY_DIR}/conan)  # Custom output directory
# setup_conan(EXTRA_ARGS --conf tools.system.package_manager:mode=install)  # Additional arguments
function(setup_conan)
    # Parse function arguments
    set(options FORCE_INSTALL)
    set(oneValueArgs OUTPUT_FOLDER PROFILE BUILD_TYPE)
    set(multiValueArgs EXTRA_ARGS)
    cmake_parse_arguments(CONAN "${options}" "${oneValueArgs}" "${multiValueArgs}" ${ARGN})
    
    # Set default values
    if(NOT CONAN_OUTPUT_FOLDER)
        set(CONAN_OUTPUT_FOLDER ${CMAKE_BINARY_DIR})
    endif()
    
    if(NOT CONAN_BUILD_TYPE)
        set(CONAN_BUILD_TYPE ${CMAKE_BUILD_TYPE})
    endif()
    
    # Check if Conan is installed
    find_program(CONAN_CMD conan)
    if(NOT CONAN_CMD)
        message(FATAL_ERROR "Conan not found! Please install conan or make sure it's in your PATH")
    endif()
    
    # Check if conan install has already been run
    set(CONAN_TOOLCHAIN_FILE "${CONAN_OUTPUT_FOLDER}/conan_toolchain.cmake")
    if(NOT EXISTS "${CONAN_TOOLCHAIN_FILE}" OR CONAN_FORCE_INSTALL)
        if(CONAN_FORCE_INSTALL)
            message(STATUS "Force reinstalling conan dependencies...")
        else()
            message(STATUS "Running conan install...")
        endif()
        
        # Build conan install command
        set(CONAN_INSTALL_CMD ${CONAN_CMD} install ${CMAKE_SOURCE_DIR} 
            --output-folder=${CONAN_OUTPUT_FOLDER} 
            --build=missing)
        
        # Add build type if specified
        if(CONAN_BUILD_TYPE)
            list(APPEND CONAN_INSTALL_CMD --settings build_type=${CONAN_BUILD_TYPE})
        endif()
        
        # Add profile if specified
        if(CONAN_PROFILE)
            list(APPEND CONAN_INSTALL_CMD --profile=${CONAN_PROFILE})
        endif()
        
        # Add extra arguments
        if(CONAN_EXTRA_ARGS)
            list(APPEND CONAN_INSTALL_CMD ${CONAN_EXTRA_ARGS})
        endif()
        
        execute_process(
            COMMAND ${CONAN_INSTALL_CMD}
            WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
            RESULT_VARIABLE CONAN_RESULT
            OUTPUT_VARIABLE CONAN_OUTPUT
            ERROR_VARIABLE CONAN_ERROR
            OUTPUT_STRIP_TRAILING_WHITESPACE
            ERROR_STRIP_TRAILING_WHITESPACE
        )
        
        if(NOT CONAN_RESULT EQUAL 0)
            message(FATAL_ERROR "Conan install failed: ${CONAN_ERROR}")
        else()
            message(STATUS "Conan install completed successfully")
            
            # Remove CMakeUserPresets.json from project root if it exists
            set(USER_PRESETS_FILE "${CMAKE_SOURCE_DIR}/CMakeUserPresets.json")
            if(EXISTS "${USER_PRESETS_FILE}")
                file(REMOVE "${USER_PRESETS_FILE}")
                message(STATUS "Removed CMakeUserPresets.json from project root")
            endif()
        endif()
    else()
        message(STATUS "Conan dependencies already installed")
    endif()
    
    # Include Conan generated files
    include(${CONAN_OUTPUT_FOLDER}/conan_toolchain.cmake OPTIONAL)
    include(${CONAN_OUTPUT_FOLDER}/conandeps.cmake OPTIONAL)
    
    # Alternative for legacy mode (if using CMakeDeps generator)
    list(APPEND CMAKE_MODULE_PATH ${CONAN_OUTPUT_FOLDER})
    # Propagate MODULE_PATH changes to parent scope
    set(CMAKE_MODULE_PATH ${CMAKE_MODULE_PATH} PARENT_SCOPE)
endfunction()

# Call the setup function with default parameters
setup_conan()


# ============================================
# Find packages
# ============================================

find_package(ZLIB REQUIRED)

# ============================================
# Target configuration
# ============================================

set(targetname demo)
add_executable(${targetname} main.cpp)

# Link libraries
target_link_libraries(${targetname} ZLIB::ZLIB)


