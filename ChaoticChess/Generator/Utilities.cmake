
function(GetDefaultCppHeaderFileExtensions out_extensions)
	set(${out_extensions} "*.h" "*.hpp" "*.inl" PARENT_SCOPE)
endfunction()

function(GetDefaultCppSourceFileExtensions out_extensions)
	set(${out_extensions} "*.c" "*.cpp" PARENT_SCOPE)
endfunction()

function(AppendCodeFilesRecursively out_header_files out_source_files top_dir relative_dirs exclude_main)
	GetDefaultCppHeaderFileExtensions(AppendCodeFilesRecursively_HEADER_EXTENSIONS)
	GetDefaultCppSourceFileExtensions(AppendCodeFilesRecursively_SOURCE_EXTENSIONS)

	set(AppendCodeFilesRecursively_${out_header_files} ${${out_header_files}})
	set(AppendCodeFilesRecursively_${out_source_files} ${${out_source_files}})

	AppendFilesRecursively(AppendCodeFilesRecursively_${out_header_files} ${top_dir} "${relative_dirs}" "${AppendCodeFilesRecursively_HEADER_EXTENSIONS}" ${exclude_main})
	AppendFilesRecursively(AppendCodeFilesRecursively_${out_source_files} ${top_dir} "${relative_dirs}" "${AppendCodeFilesRecursively_SOURCE_EXTENSIONS}" ${exclude_main})

	set(${out_header_files} ${AppendCodeFilesRecursively_${out_header_files}} PARENT_SCOPE)
	set(${out_source_files} ${AppendCodeFilesRecursively_${out_source_files}} PARENT_SCOPE)
endfunction()

function(AppendFilesRecursively out_files top_dir relative_dirs extensions exclude_main)
	foreach (relative_dir ${relative_dirs})
		set(AppendFilesRecursively_EXTENSIONS ${extensions})
		list(TRANSFORM AppendFilesRecursively_EXTENSIONS PREPEND ${relative_dir}/)

		file(GLOB_RECURSE AppendFilesRecursively_FILES RELATIVE ${top_dir} ${AppendFilesRecursively_EXTENSIONS})

		if(exclude_main)
			set(filtered_files "")
			foreach(file ${AppendFilesRecursively_FILES})
				string(TOLOWER "${file}" file_lower)
				if(NOT file_lower MATCHES "^.*main\\.cpp$")
					list(APPEND filtered_files "${file}")
				endif()
			endforeach()

			set(AppendFilesRecursively_${out_files} ${AppendFilesRecursively_${out_files}} ${filtered_files})
		else()
			set(AppendFilesRecursively_${out_files} ${AppendFilesRecursively_${out_files}} ${AppendFilesRecursively_FILES})
		endif()

    endforeach ()
	
	set(AppendFilesRecursively_${out_files} ${${out_files}} ${AppendFilesRecursively_${out_files}})

	set(${out_files} ${AppendFilesRecursively_${out_files}} PARENT_SCOPE)
endfunction()

function(AddIncludeDirectoriesToCurrentProject scope include_dirs)
	foreach (include_dir ${include_dirs})
		target_include_directories(${PROJECT_NAME} ${scope} "${include_dir}")
    endforeach ()
endfunction()

function(AddLibraryToCurrentProject root_dir source_dir)
	AppendCodeFilesRecursively(AddLibraryToCurrentProject_CODE_FILES AddLibraryToCurrentProject_CODE_FILES ${PROJECT_SOURCE_DIR} "${source_dir}" FALSE)
	AddExecutableToCurrentProject(${root_dir} "${AddLibraryToCurrentProject_CODE_FILES}" ${source_dir})
endfunction()

function(AddLibraryToCurrentTestProject root_dir source_dir)
	AppendCodeFilesRecursively(AddLibraryToCurrentProject_CODE_FILES AddLibraryToCurrentProject_CODE_FILES ${PROJECT_SOURCE_DIR} "${source_dir}" TRUE)
	set(include_dirs "${source_dir}/Code" "${source_dir}")
	AddExecutableToCurrentProject(${root_dir} "${AddLibraryToCurrentProject_CODE_FILES}" "${include_dirs}")
	target_link_libraries(${PROJECT_NAME} PRIVATE GTest::gtest_main GTest::gmock)
	target_compile_definitions(${PROJECT_NAME} PRIVATE USING_GTEST)
	include(GoogleTest)
	gtest_discover_tests(${PROJECT_NAME})
endfunction()

function(AddExecutableToCurrentProject root_dir code_files public_include_dirs)
	source_group(TREE ${root_dir} FILES ${code_files})
	add_executable(${PROJECT_NAME} ${code_files})
	AddIncludeDirectoriesToCurrentProject(PUBLIC "${public_include_dirs}")
endfunction()

function(SetLibraryCppStandard target_name cpp_standard)
	set_target_properties(${target_name} PROPERTIES
		CXX_STANDARD ${cpp_standard}
		CXX_STANDARD_REQUIRED ON)
endfunction()

function(SetCompileOptionsMSVC project_name  is_test_project)
	target_compile_options(${project_name} PUBLIC /bigobj)
	target_compile_options(${project_name} PRIVATE /WX)	#Enable Warnings as errors

	#Enable Address sanitizer on Debug
	EnableAddressSanitizerMSVC(${project_name})
	if(is_test_project)
		EnableAddressSanitizerMSVC(gtest)
    	EnableAddressSanitizerMSVC(gmock)
    	EnableAddressSanitizerMSVC(gtest_main)
    	EnableAddressSanitizerMSVC(gmock_main)

    	DeployMSVCAddressSanitizerRuntime(${project_name})	#Allow compatibility with VisualStudio's Test Explorer window
	endif()

    target_link_options(${project_name} PRIVATE		#Incremental is incompatible with Adress Sanitizer
        "$<$<CONFIG:Debug>:/INCREMENTAL:NO>"
    )
endfunction()

function(SetCompileOptionsGNU project_name is_test_project)
	target_compile_options(${project_name} PRIVATE -Werror)	#Enable Warnings as errors

	#Enable Address sanitizer on Debug
	EnableAddressSanitizerGNU(${project_name})
	if(is_test_project)
		EnableAddressSanitizerGNU(gtest)
    	EnableAddressSanitizerGNU(gmock)
    	EnableAddressSanitizerGNU(gtest_main)
    	EnableAddressSanitizerGNU(gmock_main)
	endif()
endfunction()

#Enable Address sanitizer on Debug (MSVC)
function(EnableAddressSanitizerMSVC target_name)
    target_compile_options(${target_name} PRIVATE
        "$<$<CONFIG:Debug>:/fsanitize=address>"
    )
endfunction()

#Enable Address sanitizer on Debug (CLANG/GCC)
function(EnableAddressSanitizerGNU target_name)
    target_compile_options(${target_name} PRIVATE
        "$<$<CONFIG:Debug>:-fsanitize=address>"
        "$<$<CONFIG:Debug>:-fno-omit-frame-pointer>"
    )

    target_link_options(${target_name} PRIVATE
        "$<$<CONFIG:Debug>:-fsanitize=address>"
    )
endfunction()

#Deploy MSVC AddressSanitizer runtime for Windows test executables
function(DeployMSVCAddressSanitizerRuntime target_name)
    if(WIN32 AND MSVC)

     	#Detect target architecture
        if(CMAKE_SIZEOF_VOID_P EQUAL 8)
            set(ASAN_ARCH x86_64)
        elseif(CMAKE_SIZEOF_VOID_P EQUAL 4)
            set(ASAN_ARCH i386)
        else()
            message(FATAL_ERROR "Unsupported architecture for MSVC AddressSanitizer")
        endif()

        get_filename_component(MSVC_BIN_DIR "${CMAKE_CXX_COMPILER}" DIRECTORY)	#Locate MSVC compiler directory
        set(ASAN_RUNTIME_DLL "${MSVC_BIN_DIR}/clang_rt.asan_dynamic-${ASAN_ARCH}.dll") #Locate matching AddressSanitizer runtime

        if(NOT EXISTS "${ASAN_RUNTIME_DLL}")
            message(FATAL_ERROR "MSVC AddressSanitizer runtime not found: ${ASAN_RUNTIME_DLL}")
        endif()

        add_custom_command(TARGET ${target_name} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different 
            	"${ASAN_RUNTIME_DLL}" "$<TARGET_FILE_DIR:${target_name}>"
            COMMENT "Deploying MSVC AddressSanitizer runtime"
            VERBATIM
        )
    endif()
endfunction()

function(GetProjectExternalPath full_path out_external_path)
	get_filename_component(current_path "${full_path}" ABSOLUTE)
	set(result "")

 	while(TRUE)
        #Check whether this directory contains an "External" folder
        if(IS_DIRECTORY "${current_path}/External")
            set(result "${current_path}/External")
            break()
        endif()

        #Move one directory up
        get_filename_component(parent_path "${current_path}" DIRECTORY)

        #Stop if we reached the filesystem root
        if("${parent_path}" STREQUAL "${current_path}")
            break()
        endif()

        set(current_path "${parent_path}")
    endwhile()

    # External folder not found
    if("${result}" STREQUAL "")
        message(FATAL_ERROR
            "Could not find an \"External\" directory starting from: ${full_path}"
        )
    endif()

    set(${out_external_path} "${result}" PARENT_SCOPE)
endfunction()