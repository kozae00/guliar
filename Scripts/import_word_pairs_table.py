import unreal


CSV_PATH = r"D:\workspace\guliar\Config\DefaultWordPairs.csv"
DESTINATION_PATH = "/Game/MechaLiar/Data/Words"
DESTINATION_NAME = "DT_WordPairs"
ROW_STRUCT_PATH = "/Script/guliar.GuliarWordPairRow"


def log(message: str) -> None:
    unreal.log(f"[import_word_pairs_table] {message}")


def main() -> None:
    if unreal.EditorAssetLibrary.does_asset_exist(f"{DESTINATION_PATH}/{DESTINATION_NAME}"):
        unreal.EditorAssetLibrary.delete_asset(f"{DESTINATION_PATH}/{DESTINATION_NAME}")
        log("Deleted existing DT_WordPairs asset before reimport.")

    csv_factory = unreal.CSVImportFactory()
    csv_factory.automated_import_settings.import_row_struct = unreal.load_object(
        None, ROW_STRUCT_PATH
    )
    csv_factory.automated_import_settings.import_type = unreal.CSVImportType.ECSV_DATA_TABLE

    task = unreal.AssetImportTask()
    task.filename = CSV_PATH
    task.destination_path = DESTINATION_PATH
    task.destination_name = DESTINATION_NAME
    task.automated = True
    task.replace_existing = True
    task.save = True
    task.factory = csv_factory

    unreal.AssetToolsHelpers.get_asset_tools().import_asset_tasks([task])

    imported_paths = task.get_editor_property("imported_object_paths")
    if not imported_paths:
        raise RuntimeError("Failed to import DT_WordPairs.")

    for imported_path in imported_paths:
        log(f"Imported asset: {imported_path}")


if __name__ == "__main__":
    main()
