cmake_minimum_required (VERSION 3.18)

if(CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_CONFIGURATION_TYPES "Release;Debug" CACHE STRING "" FORCE)
endif()

project(appui
  DESCRIPTION "AppUI"
  LANGUAGES CXX C
  VERSION 1.1.0
)

option(BUILD_SHARED_LIBS "Build using shared libraries" OFF)
option(APPUI_BUILD_EXAMPLES "Build AppUI examples?" ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    message(STATUS "Setting build type to 'Release' as none was specified.")
    set(CMAKE_BUILD_TYPE "Release" CACHE STRING "Choose the type of build." FORCE)
    set_property(CACHE CMAKE_BUILD_TYPE PROPERTY STRINGS "Debug" "Release")
endif()

if (MSVC)
  # Disable annoying MSVC warnings (all targets)
  add_definitions(/D "_CRT_SECURE_NO_WARNINGS")

  # Parallel build on MSVC (all targets)
  set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /MP")
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -DDEBUG")

#add_compile_options(-g -O0 -fsanitize=address -fno-omit-frame-pointer)
#add_link_options(-fsanitize=address)

if (CMAKE_CXX_COMPILER_ID MATCHES "Clang")
   set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wno-deprecated-declarations -Wno-parentheses")
endif()

# GLFW
set(GLFW_LIBRARY_TYPE OBJECT CACHE STRING "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL " " FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL " " FORCE)
set(GLFW_BUILD_DOCS OFF CACHE BOOL " " FORCE)
set(GLFW_BUILD_INSTALL OFF CACHE BOOL " " FORCE)
set(GLFW_INSTALL OFF CACHE BOOL " " FORCE)
set(GLFW_USE_CHDIR OFF CACHE BOOL " " FORCE)
add_subdirectory(src/glfw)

#if (WIN32)
  list(APPEND APPUI_EXTRA
    src/glad.c
    src/glad.h
    src/khrplatform.h)
  if (MSVC)
    set_source_files_properties(src/glad.c PROPERTIES COMPILE_FLAGS /wd4055)
  endif()
#endif()

if (${CMAKE_SYSTEM_NAME} MATCHES "BSD")
  include_directories(/usr/local/include)
  link_directories(/usr/local/lib)
  if (${CMAKE_SYSTEM_NAME} MATCHES "OpenBSD")
    include_directories(/usr/X11R6/include/)
    link_directories(/usr/X11R6/lib)
  endif()
endif()

# required libraries on different platforms
if (WIN32)
  list(APPEND APPUI_LIBS opengl32)
elseif (APPLE)
  find_library(cocoa_library Cocoa)
  find_library(iokit_library IOKit)
  list(APPEND APPUI_LIBS ${cocoa_library} ${iokit_library})
  mark_as_advanced(cocoa_library iokit_library)

  find_library(corevideo_library CoreVideo)
  find_library(opengl_library OpenGL)

  # Disable OpenGL deprecation warnings
  add_definitions(-DGL_SILENCE_DEPRECATION)
  list(APPEND APPUI_LIBS ${opengl_library} ${corevideo_library})
  mark_as_advanced(opengl_library corevideo_library)
elseif (CMAKE_SYSTEM MATCHES "Linux" OR CMAKE_SYSTEM_NAME MATCHES "BSD")
  list(APPEND APPUI_LIBS X11 pthread)
  list(APPEND APPUI_LIBS GL)
  if (NOT CMAKE_SYSTEM_NAME MATCHES "OpenBSD")
    list(APPEND APPUI_LIBS rt)
  endif()
  if (CMAKE_SYSTEM MATCHES "Linux")
    list(APPEND APPUI_LIBS dl)
  endif()
endif()

if (CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-Wno-unused-function)
elseif (MSVC)
    add_compile_options(/wd4505)
endif()

if (APPLE AND CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-fobjc-arc)
endif()

list(APPEND APPUI_EXTRA $<TARGET_OBJECTS:glfw>)

add_library(appui

src/nanovg/nanovg.c

# merge GLAD & GLFW into the lib
${APPUI_EXTRA}

src/res/binary_res.cpp
src/appwindow.cpp
src/binding.cpp
src/buttons.cpp
src/checkbox.cpp
src/color.cpp
src/combobox.cpp
src/commondialog.cpp
src/container.cpp
src/dialog.cpp
src/filelist.cpp
src/geometry.cpp
src/glfw.cpp
src/graphics.cpp
src/graphicsNVG.cpp
src/icons.cpp
src/image.cpp
src/imagedata.cpp
src/inner.cpp
src/knob.cpp
src/layout.cpp
src/list.cpp
src/menu.cpp
src/mix.cpp
src/model.cpp
src/progress.cpp
src/radiobox.cpp
src/resources.cpp
src/scroller.cpp
src/settings.cpp
src/slider.cpp
src/spacer.cpp
src/splitview.cpp
src/switch.cpp
src/system.cpp
src/tabview.cpp
src/table.cpp
src/text.cpp
src/textedit.cpp
src/theme.cpp
src/utf.cpp
src/validator.cpp
src/widget.cpp
src/window.cpp
src/rcobject.cpp
src/colorwidgets.cpp
src/spinbox.cpp
)

# Enable a set of warnings
if (MSVC)
    target_compile_options(appui PRIVATE "/W3")
elseif (CMAKE_C_COMPILER_ID STREQUAL "GNU" OR
        CMAKE_C_COMPILER_ID STREQUAL "Clang" OR
        CMAKE_C_COMPILER_ID STREQUAL "AppleClang")

    target_compile_options(appui PRIVATE "-Wall")
endif()

target_compile_definitions(appui
  PRIVATE DUMMY
)

target_include_directories(appui PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

target_link_libraries(appui PUBLIC ${APPUI_LIBS})

# suppress warnings while compiling NanoVG
if (CMAKE_COMPILER_IS_GNUCC)
  set_source_files_properties(src/nanovg/nanovg.c PROPERTIES COMPILE_FLAGS -Wno-unused-result)
elseif(MSVC)
  set_source_files_properties(src/nanovg/nanovg.c PROPERTIES COMPILE_FLAGS "/wd4005 /wd4456 /wd4457")
endif()

if (APPUI_BUILD_EXAMPLES)
  add_executable(hello   WIN32   examples/hello.cpp)  
  add_executable(chat   WIN32   examples/chat.cpp)
  add_executable(binding   WIN32   examples/binding.cpp)
  add_executable(counter   WIN32   examples/counter.cpp)
  add_executable(icons   WIN32   examples/icons.cpp)
  add_executable(colors   WIN32   examples/colors.cpp)
  add_executable(todo   WIN32   examples/todo.cpp)
  add_executable(widgets   WIN32 examples/widgets.cpp)
  add_executable(schemeeditor   WIN32   examples/schemeeditor.cpp)
  add_executable(bin2src   examples/bin2src.cpp)
  add_executable(template   examples/template.cpp)

  target_link_libraries(hello	appui)
  target_link_libraries(binding	appui)
  target_link_libraries(chat	appui)
  target_link_libraries(counter	appui)
  target_link_libraries(todo	appui)
  target_link_libraries(widgets	appui)
  target_link_libraries(icons	appui)
  target_link_libraries(colors	appui)
  target_link_libraries(schemeeditor appui)
  target_link_libraries(template appui)
  target_link_libraries(bin2src) 
endif()

set(CMAKE_SUPPRESS_REGENERATION true)
