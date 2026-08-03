import unreal


def main() -> None:
    targets = [
        unreal.EditorLoadingAndSavingUtils.new_blank_map,
        unreal.EditorLoadingAndSavingUtils.save_map,
        unreal.EditorLoadingAndSavingUtils.save_current_level,
    ]

    for target in targets:
        unreal.log(f"[inspect_save_map_signature] {target}")
        unreal.log(f"[inspect_save_map_signature] doc={getattr(target, '__doc__', '')}")


if __name__ == "__main__":
    main()
