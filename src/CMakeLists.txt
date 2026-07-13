file(GLOB_RECURSE SOURCE_FILES CONFIGURE_DEPENDS *.c)
file(GLOB_RECURSE HEADER_FILES CONFIGURE_DEPENDS *.h)

<<<<<<< HEAD
target_sources(${PROJECT_NAME} PRIVATE ${SOURCE_FILES} ${HEADER_FILES} "cell.h" "cell.c"   "player.h" "player.c" "enemy.c" "enemy.h" "direction.h"  "grid.h" "grid.c")
=======
target_sources(${PROJECT_NAME} PRIVATE ${SOURCE_FILES} ${HEADER_FILES} "cell.h" "cell.c"   "player.h" "player.c" "enemy.c" "enemy.h")
>>>>>>> Origin
