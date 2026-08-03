import unreal


MAP_PATH = "/Game/MechaLiar/Maps/L_Lobby"


def main():
    unreal.EditorLevelLibrary.load_level(MAP_PATH)
    mesh_actor = unreal.EditorLevelLibrary.spawn_actor_from_class(
        unreal.StaticMeshActor,
        unreal.Vector(0.0, 0.0, -50.0),
        unreal.Rotator(0.0, 0.0, 0.0),
    )
    mesh = unreal.EditorAssetLibrary.load_asset("/Engine/BasicShapes/Cube.Cube")
    mesh_component = mesh_actor.get_component_by_class(unreal.StaticMeshComponent)
    mesh_component.set_static_mesh(mesh)
    mesh_actor.set_actor_scale3d(unreal.Vector(20.0, 20.0, 1.0))

    world = unreal.EditorLevelLibrary.get_editor_world()
    unreal.EditorLoadingAndSavingUtils.save_map(world, MAP_PATH)


if __name__ == "__main__":
    main()
