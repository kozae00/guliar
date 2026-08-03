import unreal


MAP_PATH = "/Game/MechaLiar/Maps/L_Game"
ROOM_SPACING = 5000.0


def log(message: str) -> None:
    unreal.log(f"[create_phase3_room_bounds] {message}")


def find_actor_class():
    actor_class = unreal.load_class(None, "/Script/guliar.GuliarRoomBounds")
    if not actor_class:
        raise RuntimeError("Failed to load /Script/guliar.GuliarRoomBounds")
    return actor_class


def destroy_existing_room_bounds():
    for actor in unreal.EditorLevelLibrary.get_all_level_actors():
        if actor.get_class().get_name() == "GuliarRoomBounds":
            unreal.EditorLevelLibrary.destroy_actor(actor)


def main():
    actor_class = find_actor_class()
    unreal.EditorLevelLibrary.load_level(MAP_PATH)
    destroy_existing_room_bounds()

    for index in range(8):
        row = index // 4
        col = index % 4
        location = unreal.Vector(col * ROOM_SPACING, row * ROOM_SPACING, 80.0)
        actor = unreal.EditorLevelLibrary.spawn_actor_from_class(actor_class, location, unreal.Rotator(0.0, 0.0, 0.0))
        actor.set_editor_property("room_index", index)
        actor.set_actor_label(f"RB_Room_{index:02d}")

    world = unreal.EditorLevelLibrary.get_editor_world()
    if not unreal.EditorLoadingAndSavingUtils.save_map(world, MAP_PATH):
        raise RuntimeError("Failed to save L_Game after spawning room bounds")

    log("Spawned 8 room bounds actors")


if __name__ == "__main__":
    main()
