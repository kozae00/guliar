import unreal


def main() -> None:
    names = sorted(name for name in dir(unreal.EditorLoadingAndSavingUtils) if "save" in name.lower() or "map" in name.lower())
    for name in names:
        unreal.log(f"[inspect_editor_loading_utils] {name}")


if __name__ == "__main__":
    main()
