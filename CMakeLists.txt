cmake_minimum_required(VERSION 3.16)

project(BackupSystem VERSION 0.1 LANGUAGES CXX)

# ==== Qt настройки ====
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC OFF)
set(CMAKE_AUTOMOC OFF)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ==== Qt ====
find_package(Qt6 REQUIRED COMPONENTS Widgets Concurrent)

# ==== ВСЕ .cpp ФАЙЛЫ ====
set(SOURCES
    src/main.cpp
    src/ui/mainwindow.cpp
    src/domain/BackupJob.cpp
    src/domain/Schedule.cpp
    src/domain/RetentionPolicy.cpp
    src/domain/RestorePoint.cpp
    src/application/JobService.cpp
    src/application/BackupService.cpp
    src/application/RestoreService.cpp
    src/application/StorageService.cpp
    src/application/ApplicationFacade.cpp
    src/infrastructure/FileService.cpp
    src/infrastructure/HashService.cpp
    src/infrastructure/DiffService.cpp
    src/infrastructure/CompressionService.cpp
    src/infrastructure/RetentionService.cpp
    src/infrastructure/JobRepository.cpp
    src/dto/JobConverter.cpp
)

# ==== ВСЕ .h ФАЙЛЫ ====
set(HEADERS
    src/ui/mainwindow.h
    include/domain/BackupJob.h
    include/domain/Schedule.h
    include/domain/RetentionPolicy.h
    include/domain/RestorePoint.h
    include/domain/BackupType.h
    include/application/JobService.h
    include/application/BackupService.h
    include/application/RestoreService.h
    include/application/StorageService.h
    include/application/ApplicationFacade.h
    include/infrastructure/FileService.h
    include/infrastructure/HashService.h
    include/infrastructure/DiffService.h
    include/infrastructure/CompressionService.h
    include/infrastructure/RetentionService.h
    include/infrastructure/JobRepository.h
    include/dto/BackupJobDTO.h
    include/dto/JobConverter.h
)

# ==== .ui ФАЙЛЫ ====
set(UI_FILES
    src/ui/mainwindow.ui
)

# ==== РУЧНОЙ MOC ====
qt6_wrap_cpp(MOC_SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/src/ui/mainwindow.h)

# ==== РУЧНОЙ UIC ====
qt6_wrap_ui(UI_HEADERS ${UI_FILES})

# ==== Пути к ZLIB из vcpkg ====
set(ZLIB_INCLUDE_DIR "C:/dev/vcpkg/vcpkg/installed/x64-windows/include")
set(ZLIB_LIBRARY "C:/dev/vcpkg/vcpkg/installed/x64-windows/lib/zlib.lib")

# ==== Исполняемый файл ====
add_executable(BackupSystem ${SOURCES} ${MOC_SOURCES} ${UI_HEADERS})

# ==== include пути ====
target_include_directories(BackupSystem PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_BINARY_DIR}
    ${ZLIB_INCLUDE_DIR}
)

# ==== линковка ====
target_link_libraries(BackupSystem
    Qt6::Widgets
    Qt6::Concurrent
    ${ZLIB_LIBRARY}
)
