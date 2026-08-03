import unreal


MAP_ROOT = "/Game/MechaLiar/Maps"
MAP_NAMES = [
    "L_MainMenu",
    "L_Lobby",
    "L_Game",
]


def log(message: str) -> None:
    unreal.log(f"[create_phase1_maps] {message}")


def ensure_map_exists(map_name: str) -> None:
    map_asset_path = f"{MAP_ROOT}/{map_name}"

    if unreal.EditorAssetLibrary.does_asset_exist(map_asset_path):
        log(f"Map already exists: {map_asset_path}")
        return

    world = unreal.EditorLoadingAndSavingUtils.new_blank_map(False)
    if not world:
        raise RuntimeError(f"Failed to create blank map for {map_asset_path}")

    saved = unreal.EditorLoadingAndSavingUtils.save_map(world, map_asset_path)
    if not saved:
        raise RuntimeError(f"Failed to save map: {map_asset_path}")

    log(f"Created map: {map_asset_path} ({world.get_name()})")


def main() -> None:
    for map_name in MAP_NAMES:
        ensure_map_exists(map_name)


if __name__ == "__main__":
    main()
