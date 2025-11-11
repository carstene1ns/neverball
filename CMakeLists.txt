cmake_minimum_required(VERSION 3.18...4.0 FATAL_ERROR)

set(CMAKE_TOOLCHAIN_FILE "$ENV{DEVKITPRO}/cmake/Switch.cmake")

project(Neverball LANGUAGES C VERSION 1.6.0)

# global options
set(CMAKE_POSITION_INDEPENDENT_CODE ON)
set(CMAKE_C_STANDARD 11)

# dependencies
find_package(OpenGL REQUIRED)
find_package(SDL2 REQUIRED)
find_package(SDL2_ttf REQUIRED)
find_package(PNG REQUIRED)
find_package(JPEG REQUIRED)
find_package(PkgConfig QUIET REQUIRED)
pkg_check_modules(VORBIS vorbisfile IMPORTED_TARGET)
pkg_check_modules(CURL libcurl IMPORTED_TARGET)

# for all targets
configure_file(switch/version.h.in version.h @ONLY)
include_directories(share switch ${CMAKE_BINARY_DIR})
add_definitions(-DENABLE_OPENGLES=1 -DENABLE_FETCH=1 -DENABLE_VERSION=1
	-DENABLE_NLS=1 -DENABLE_HMD=0 -DENABLE_RADIANT_CONSOLE=0
	-DCONFIG_DATA="data" -DCONFIG_LOCALE="romfs:/" -DCONFIG_USER="config")

# shared library
add_library(NeverCommon STATIC
	share/array.c
	share/audio.c
	share/ball.c
	share/base_config.c
	share/base_image.c
	share/binary.c
	share/cmd.c
	share/common.c
	share/config.c
	share/dir.c
	share/ease.c
	share/fbo.c
	share/fetch_curl.c
	share/font.c
	share/fs_common.c
	share/fs_jpg.c
	share/fs_ov.c
	share/fs_png.c
	share/fs_stdio.c
	share/geom.c
	share/glext.c
	share/glsl.c
	share/gui.c
	share/hmd_null.c
	share/image.c
	share/joy.c
	share/lang.c
	share/list.c
	share/log.c
	share/mtrl.c
	share/package.c
	share/part.c
	share/queue.c
	share/solid_all.c
	share/solid_base.c
	share/solid_draw.c
	share/solid_sim_sol.c
	share/solid_vary.c
	share/st_common.c
	share/st_package.c
	share/state.c
	share/text.c
	share/theme.c
	share/tilt_null.c
	share/transition.c
	share/vec3.c
	share/video.c
	share/zip.c
	# added
	switch/gettext.c)
target_link_libraries(NeverCommon PUBLIC
	OpenGL::EGL -lGLESv1_CM
	SDL2::SDL2 SDL2_ttf::SDL2_ttf-static
	PNG::PNG JPEG::JPEG PkgConfig::VORBIS PkgConfig::CURL)

# Neverball
add_executable(Neverball
	ball/demo.c
	ball/demo_dir.c
	ball/game_client.c
	ball/game_common.c
	ball/game_draw.c
	ball/game_proxy.c
	ball/game_server.c
	ball/hud.c
	ball/level.c
	ball/main.c
	ball/progress.c
	ball/score.c
	ball/set.c
	ball/st_ball.c
	ball/st_conf.c
	ball/st_demo.c
	ball/st_done.c
	ball/st_fail.c
	ball/st_goal.c
	ball/st_help.c
	ball/st_level.c
	ball/st_name.c
	ball/st_over.c
	ball/st_pause.c
	ball/st_play.c
	ball/st_save.c
	ball/st_set.c
	ball/st_shared.c
	ball/st_start.c
	ball/st_title.c
	ball/util.c
	# added
	switch/runtime.c)
target_link_libraries(Neverball PRIVATE NeverCommon)
nx_generate_nacp(Neverball.nacp NAME "Neverball"
	AUTHOR "Neverball authors, carstene1ns"
	VERSION ${PROJECT_VERSION})
nx_create_nro(Neverball
	NACP Neverball.nacp
	ICON dist/neverball.jpg
	ROMFS po)

# Neverputt
add_executable(Neverputt
	putt/course.c
	putt/game.c
	putt/hole.c
	putt/hud.c
	putt/main.c
	putt/st_all.c
	putt/st_conf.c
	# added
	switch/runtime.c)
target_link_libraries(Neverputt PRIVATE NeverCommon)
nx_generate_nacp(Neverputt.nacp NAME "Neverputt"
	AUTHOR "Neverputt authors, carstene1ns"
	VERSION ${PROJECT_VERSION})
nx_create_nro(Neverputt
	NACP Neverputt.nacp
	ICON dist/neverputt.jpg
	ROMFS po)
