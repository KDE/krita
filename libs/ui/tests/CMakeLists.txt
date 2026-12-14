if (NOT ANDROID)
    kis_add_test(KisVideoExportOptionsTest.cpp
        ../animation/VideoExportOptionsDialog.cpp
        ../animation/KisHDRMetadataOptions.cpp
        TEST_NAME KisVideoExportOptionsTest
        LINK_LIBRARIES kritaui kritatestsdk
    )
    target_include_directories(KisVideoExportOptionsTest PRIVATE ${CMAKE_CURRENT_BINARY_DIR}/..)
endif()

kis_add_tests(
    kis_image_view_converter_test.cpp
    kis_shape_selection_test.cpp
    kis_clipboard_test.cpp
    kis_coordinates_converter_test.cpp
    kis_grid_config_test.cpp
    kis_temporary_paint_constraint_test.cpp
    kis_stabilized_events_sampler_test.cpp
    kis_shape_commands_test.cpp
    kis_stop_gradient_editor_test.cpp
    kis_multinode_property_test.cpp
    KisFrameSerializerTest.cpp
    KisFrameCacheStoreTest.cpp
    kis_animation_exporter_test.cpp
    kis_prescaled_projection_test.cpp
    kis_animation_importer_test.cpp
    KisSpinBoxSplineUnitConverterTest.cpp
    KisDocumentReplaceTest.cpp
    KisRssReaderTest.cpp
    kis_derived_resources_test.cpp
    kis_animation_frame_cache_test.cpp
    kis_shape_layer_test.cpp
    KisSafeDocumentLoaderTest.cpp
    KisInputProfileManagerTest.cpp
    KisCollaborationTest.cpp

    LINK_LIBRARIES kritaui kritalibkis kritatestsdk
    )

# With Qt5 the test needs the surface color spaces that only
# the Qt patched by Krita has
if (QT_MAJOR_VERSION STREQUAL "5")
    include(CheckCXXSourceCompiles)
    set(CMAKE_REQUIRED_INCLUDES ${Qt5Core_INCLUDE_DIRS} ${Qt5Gui_INCLUDE_DIRS})
    set(CMAKE_REQUIRED_LIBRARIES ${Qt5Core_LIBRARIES} ${Qt5Gui_LIBRARIES})

    check_cxx_source_compiles("
        #include <QSurfaceFormat>
        int main() {
            return QSurfaceFormat::scRGBColorSpace + QSurfaceFormat::bt2020PQColorSpace;
        }
        "
        HAVE_SURFACE_COLOR_SPACES
    )

    unset(CMAKE_REQUIRED_INCLUDES)
    unset(CMAKE_REQUIRED_LIBRARIES)
else()
    set(HAVE_SURFACE_COLOR_SPACES TRUE)
endif()

if (HAVE_SURFACE_COLOR_SPACES)
    kis_add_test(KisSurfaceColorSpaceWrapperTest.cpp
        TEST_NAME KisSurfaceColorSpaceWrapperTest
        LINK_LIBRARIES kritaui kritatestsdk
    )
endif()

kis_add_tests(
    kis_doc2_test.cpp
    kis_file_layer_test.cpp
    LINK_LIBRARIES kritaui kritatransformmaskstubs
    )

if (ENABLE_UPDATERS)
if (UNIX)
    kis_add_test( KisAppimageUpdaterTest.cpp
        TEST_NAME KisAppimageUpdaterTest
        LINK_LIBRARIES kritaui kritatestsdk
        )
endif()

kis_add_test( KisManualUpdaterTest.cpp ../../../sdk/tests/testutil.cpp MockMultiFeedRssModel.cpp
    TEST_NAME KisManualUpdaterTest
    LINK_LIBRARIES kritaui kritatestsdk
    )
endif()


kis_add_test( KisMultiFeedRssModelTest.cpp ../../../sdk/tests/testutil.cpp MockNetworkAccessManager.cpp
    TEST_NAME KisMultiFeedRssModelTest
    LINK_LIBRARIES kritaui kritatestsdk
    )


kis_add_test( kis_selection_decoration_test.cpp ../../../sdk/tests/stroke_testing_utils.cpp
    TEST_NAME KisSelectionDecorationTest
    LINK_LIBRARIES kritaui kritatestsdk
    )

kis_add_test( kis_node_dummies_graph_test.cpp ../../../sdk/tests/testutil.cpp
    TEST_NAME KisNodeDummiesGraphTest
    LINK_LIBRARIES kritaui kritatestsdk
    )

kis_add_test( kis_node_shapes_graph_test.cpp ../../../sdk/tests/testutil.cpp
    TEST_NAME KisNodeShapesGraphTest
    LINK_LIBRARIES kritaui kritatestsdk
    )

kis_add_test( kis_model_index_converter_test.cpp ../../../sdk/tests/testutil.cpp
    TEST_NAME KisModelIndexConverterTest
    LINK_LIBRARIES kritaui kritatestsdk
    )


kis_add_test( kis_categorized_list_model_test.cpp modeltest.cpp
    TEST_NAME KisCategorizedListModelTest
    LINK_LIBRARIES kritaui kritatestsdk
    )

kis_add_test( kis_node_juggler_compressed_test.cpp  ../../../sdk/tests/testutil.cpp
    TEST_NAME KisNodeJugglerCompressedTest
    LINK_LIBRARIES kritaui kritatestsdk
    )

set_source_files_properties(
    kis_input_manager_test.cpp
    PROPERTIES
    INCLUDE_DIRECTORIES "${Qt${QT_MAJOR_VERSION}Gui_PRIVATE_INCLUDE_DIRS}"
    )

kis_add_test(
    kis_input_manager_test.cpp ../../../sdk/tests/testutil.cpp
    TEST_NAME KisInputManagerTest
    LINK_LIBRARIES kritaui kritatestsdk
    )

kis_add_test(
    kis_node_model_test.cpp modeltest.cpp
    TEST_NAME kis_node_model_test
    LINK_LIBRARIES kritaui kritatestsdk
    )

kis_add_test( kis_shape_controller_test.cpp kis_dummies_facade_base_test.cpp
    TEST_NAME kis_shape_controller_test
    LINK_LIBRARIES kritaui kritatestsdk
    )

kis_add_test( kis_dummies_facade_test.cpp kis_dummies_facade_base_test.cpp ../../../sdk/tests/testutil.cpp
    TEST_NAME kis_dummies_facade_test
    LINK_LIBRARIES kritaui kritatestsdk
    )

kis_add_test(
    kis_view_signals_test.cpp "${CMAKE_BINARY_DIR}/krita/krita.qrc"
    TEST_NAME kis_view_signals_test
    LINK_LIBRARIES kritaui kritalibkis kritatestsdk
    )

kis_add_test(move_selection_stroke_test.cpp  ../../../sdk/tests/stroke_testing_utils.cpp
        TEST_NAME MoveSelectionStrokeTest
        LINK_LIBRARIES kritadefaulttools_static kritabasicflakes kritaui kritatestsdk
)

##### Tests that currently fail and should be fixed #####

# Works under Linux but does not work under Windows
krita_add_broken_unit_test(
    kis_painting_assistants_decoration_test.cpp ../../../sdk/tests/testutil.cpp
    TEST_NAME KisPaintingAssistantsDecorationTest
    LINK_LIBRARIES kritaui kritatestsdk
    )

krita_add_broken_unit_test( freehand_stroke_test.cpp  $<TARGET_PROPERTY:kritatestsdk,SOURCE_DIR>/stroke_testing_utils.cpp
    TEST_NAME FreehandStrokeTest
    LINK_LIBRARIES kritaui kritatestsdk
    )

krita_add_broken_unit_test( FreehandStrokeBenchmark.cpp  $<TARGET_PROPERTY:kritatestsdk,SOURCE_DIR>/stroke_testing_utils.cpp
    TEST_NAME FreehandStrokeBenchmark
    LINK_LIBRARIES kritaui kritatestsdk
    )

krita_add_broken_unit_test( KisPaintOnTransparencyMaskTest.cpp  $<TARGET_PROPERTY:kritatestsdk,SOURCE_DIR>/stroke_testing_utils.cpp
    TEST_NAME KisPaintOnTransparencyMaskTest
    LINK_LIBRARIES kritaui kritatestsdk
    )

krita_add_broken_unit_test( fill_processing_visitor_test.cpp  $<TARGET_PROPERTY:kritatestsdk,SOURCE_DIR>/stroke_testing_utils.cpp
    TEST_NAME FillProcessingVisitorTest
    LINK_LIBRARIES kritaui kritatestsdk
    )

krita_add_broken_unit_test( filter_stroke_test.cpp ../../../sdk/tests/stroke_testing_utils.cpp
    TEST_NAME FilterStrokeTest
    LINK_LIBRARIES kritaui kritatestsdk
    )

krita_add_broken_unit_test( kis_selection_manager_test.cpp
    TEST_NAME KisSelectionManagerTest
    LINK_LIBRARIES kritaui kritatestsdk
    )
#set_tests_properties(libs-ui-KisSelectionManagerTest PROPERTIES TIMEOUT 300)

krita_add_broken_unit_test( kis_node_manager_test.cpp
    TEST_NAME KisNodeManagerTest
    LINK_LIBRARIES kritaui kritatestsdk
    )

krita_add_broken_unit_test( kis_action_manager_test.cpp
    TEST_NAME KisActionManagerTest
    LINK_LIBRARIES kritaui kritatestsdk
    )

krita_add_broken_unit_test( kis_categories_mapper_test.cpp testing_categories_mapper.cpp
    TEST_NAME KisCategoriesMapperTest
    LINK_LIBRARIES kritaui kritatestsdk
    )


if (${INSTALL_BENCHMARKS})
    install(TARGETS FreehandStrokeBenchmark  ${INSTALL_TARGETS_DEFAULT_ARGS})

    install(FILES data/testing_200px_colorsmudge_default_dulling_old_sa.kpp
        data/testing_200px_colorsmudge_default_dulling_new_nsa.kpp
        data/testing_200px_colorsmudge_default_dulling_new_sa.kpp
        data/testing_800px_colorsmudge_default_dulling_new_sa.kpp
        data/testing_200px_colorsmudge_default_dulling_old_nsa.kpp
        data/testing_200px_colorsmudge_default_smearing_new_nsa.kpp
        data/testing_200px_colorsmudge_default_smearing_new_sa.kpp
        data/testing_200px_colorsmudge_default_smearing_old_nsa.kpp
        data/testing_200px_colorsmudge_default_smearing_old_sa.kpp
        data/testing_200px_colorsmudge_lightness_smearing_new_nsa_maskmode.kpp
        data/testing_200px_colorsmudge_lightness_smearing_new_nsa_nopt.kpp
        data/testing_200px_colorsmudge_lightness_smearing_new_nsa_ptoverlay.kpp
        data/testing_200px_colorsmudge_lightness_smearing_new_nsa_ptoverwrite.kpp
        data/testing_1000px_auto_default.kpp
        data/testing_1000px_auto_gaussian.kpp
        data/testing_1000px_auto_gaussian_rect.kpp
        data/testing_1000px_auto_rectangular.kpp
        data/testing_1000px_auto_soft.kpp
        data/testing_1000px_auto_soft_rect.kpp
        data/testing_1000px_stamp_450_rotated.kpp
        data/3_texture.png
        data/DA_RGBA\ bluegreen_small1.png
        DESTINATION ${CMAKE_INSTALL_BINDIR}/data)
endif()
