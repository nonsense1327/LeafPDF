cmake_minimum_required(VERSION 3.25)
project(LeafPDF VERSION 0.8.0 LANGUAGES CXX)
if(NOT WIN32)
  message(FATAL_ERROR "LeafPDF currently targets Windows 10/11 x64 only.")
endif()
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_WIN32_EXECUTABLE TRUE)

set(PDFIUM_ROOT "${CMAKE_SOURCE_DIR}/third_party/pdfium" CACHE PATH "Bundled PDFium SDK")
find_path(PDFIUM_INCLUDE_DIR fpdfview.h PATHS "${PDFIUM_ROOT}/include/public" REQUIRED NO_DEFAULT_PATH)
find_library(PDFIUM_LIBRARY NAMES pdfium pdfium.dll PATHS "${PDFIUM_ROOT}/lib" REQUIRED NO_DEFAULT_PATH)
find_package(qpdf CONFIG REQUIRED)
if(TARGET qpdf::libqpdf)
  set(LEAFPDF_QPDF_TARGET qpdf::libqpdf)
elseif(TARGET qpdf::qpdf)
  set(LEAFPDF_QPDF_TARGET qpdf::qpdf)
else()
  message(FATAL_ERROR "qpdf was found, but its CMake package exports no supported qpdf target.")
endif()

add_executable(LeafPDF WIN32
  src/main.cpp src/App.cpp src/PdfiumDocument.cpp src/PdfOperations.cpp)
target_include_directories(LeafPDF PRIVATE "${PDFIUM_INCLUDE_DIR}")
target_link_libraries(LeafPDF PRIVATE "${PDFIUM_LIBRARY}" ${LEAFPDF_QPDF_TARGET} comdlg32 gdi32 user32)
target_compile_definitions(LeafPDF PRIVATE UNICODE _UNICODE NOMINMAX WIN32_LEAN_AND_MEAN)
if(MSVC)
  target_compile_options(LeafPDF PRIVATE /W4 /permissive- /EHsc /utf-8)
endif()

add_custom_command(TARGET LeafPDF POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy_if_different
    "${PDFIUM_ROOT}/bin/pdfium.dll" "$<TARGET_FILE_DIR:LeafPDF>"
  VERBATIM)
