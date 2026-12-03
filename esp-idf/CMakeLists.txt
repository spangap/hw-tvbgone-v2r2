# hw-tvbgone-v2r2 board HAL — an ordinary spangap component (not a buildable).
#
# The board bring-up (tvbgone_board.cpp: IR LED park, input pins, sys.board) and
# the board's self-assertion (detect.cpp: detect_hw, called before the first
# onStart). app_main is generated into the buildable that adds this board.
include(${CMAKE_CURRENT_LIST_DIR}/spangap_requires.cmake)
idf_component_register(
    SRCS
        "src/tvbgone_board.cpp"
        "src/detect.cpp"
        ${SPANGAP_CONDITIONAL_SRCS}
    INCLUDE_DIRS "include" ${SPANGAP_CONDITIONAL_INCLUDE_DIRS}
    REQUIRES
        ${SPANGAP_REQUIRES}
        driver
)
