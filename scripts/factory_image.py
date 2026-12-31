Import("env")

import os
import subprocess


def build_factory_image(source, target, env):
    output = os.path.join(env.subst("$BUILD_DIR"), "gear-indexer-cyd-st7789.factory.bin")
    command = [
        env.subst("$PYTHONEXE"),
        env.subst("$UPLOADER"),
        "--chip", "esp32",
        "merge_bin",
        "-o", output,
        "--flash_mode", "dio",
        "--flash_freq", "40m",
        "--flash_size", "4MB",
    ]
    for offset, path in env["FLASH_EXTRA_IMAGES"]:
        command.extend((str(offset), env.subst(str(path))))
    command.extend((env.subst("$ESP32_APP_OFFSET"), str(source[0])))
    subprocess.run(command, check=True)
    print("Factory image: " + output)


env.AddCustomTarget(
    name="factory",
    dependencies=["$BUILD_DIR/${PROGNAME}.bin"],
    actions=[build_factory_image],
    title="Build ESPHome Web factory image",
    description="Merge the bootloader, partitions, boot app and application",
)
