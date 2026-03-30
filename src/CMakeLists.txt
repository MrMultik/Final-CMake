add_executable(search_engine
    main.cpp
    ConverterJSON.cpp
    InvertedIndex.cpp
    SearchServer.cpp
)

target_include_directories(search_engine PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

# The project includes a local copy of the single-header nlohmann::json
# implementation under `json/`. Do not call find_package here to avoid
# requiring an external package manager during configure.

# Ensure runtime data files are available next to the built executable so
# the program can open "config.json" and "requests.json" using relative paths.
add_custom_command(TARGET search_engine POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${CMAKE_SOURCE_DIR}/config.json $<TARGET_FILE_DIR:search_engine>
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${CMAKE_SOURCE_DIR}/requests.json $<TARGET_FILE_DIR:search_engine>
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/resources $<TARGET_FILE_DIR:search_engine>/resources
)
