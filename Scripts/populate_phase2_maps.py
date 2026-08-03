import unreal


MAP_ROOT = "/Game/MechaLiar/Maps"
LOBBY_MAP = f"{MAP_ROOT}/L_Lobby"
GAME_MAP = f"{MAP_ROOT}/L_Game"

def log(message: str) -> None:
    unreal.log(f"[populate_phase2_maps] {message}")


def destroy_all_level_actors() -> None:
    protected_classes = {
        "WorldSettings",
        "Brush",
        "DefaultPhysicsVolume",
    }
    for actor in unreal.EditorLevelLibrary.get_all_level_actors():
        if actor.get_class().get_name() in protected_classes:
            continue
        unreal.EditorLevelLibrary.destroy_actor(actor)


def spawn_target_point(name: str, location: unreal.Vector) -> None:
    actor = unreal.EditorLevelLibrary.spawn_actor_from_class(unreal.TargetPoint, location, unreal.Rotator(0.0, 0.0, 0.0))
    actor.set_actor_label(name)


def spawn_player_start(name: str, location: unreal.Vector, yaw: float = 0.0) -> None:
    actor = unreal.EditorLevelLibrary.spawn_actor_from_class(unreal.PlayerStart, location, unreal.Rotator(0.0, yaw, 0.0))
    actor.set_actor_label(name)


def add_common_lighting() -> None:
    sun = unreal.EditorLevelLibrary.spawn_actor_from_class(unreal.DirectionalLight, unreal.Vector(-1500.0, 2000.0, 2500.0), unreal.Rotator(-35.0, 25.0, 0.0))
    sun_component = sun.get_component_by_class(unreal.DirectionalLightComponent)
    sun_component.set_editor_property("intensity", 8.0)

    sky = unreal.EditorLevelLibrary.spawn_actor_from_class(unreal.SkyLight, unreal.Vector(0.0, 0.0, 200.0), unreal.Rotator(0.0, 0.0, 0.0))
    sky_component = sky.get_component_by_class(unreal.SkyLightComponent)
    sky_component.set_editor_property("intensity", 1.0)


def save_open_map(map_path: str) -> None:
    world = unreal.EditorLevelLibrary.get_editor_world()
    if not unreal.EditorLoadingAndSavingUtils.save_map(world, map_path):
        raise RuntimeError(f"Failed to save map: {map_path}")


def populate_lobby() -> None:
    unreal.EditorLevelLibrary.load_level(LOBBY_MAP)
    destroy_all_level_actors()
    add_common_lighting()

    spawn_player_start("PS_Lobby_00", unreal.Vector(0.0, -200.0, 120.0), 0.0)
    spawn_target_point("TP_Lobby_Center", unreal.Vector(0.0, 0.0, 80.0))
    spawn_target_point("TP_Lobby_UIAnchor", unreal.Vector(0.0, 350.0, 80.0))
    save_open_map(LOBBY_MAP)
    log("Populated L_Lobby")


def populate_game() -> None:
    unreal.EditorLevelLibrary.load_level(GAME_MAP)
    destroy_all_level_actors()
    add_common_lighting()

    room_spacing = 5000.0
    for index in range(8):
        row = index // 4
        col = index % 4
        origin = unreal.Vector(col * room_spacing, row * room_spacing, 80.0)
        spawn_target_point(f"TP_Room_{index:02d}_Center", origin)
        spawn_player_start(f"PS_Room_{index:02d}", origin + unreal.Vector(0.0, -250.0, 40.0), 0.0)

    spawn_target_point("TP_Game_Overview", unreal.Vector(7500.0, -1800.0, 220.0))
    save_open_map(GAME_MAP)
    log("Populated L_Game")


def main() -> None:
    populate_lobby()
    populate_game()


if __name__ == "__main__":
    main()
