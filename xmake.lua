add_rules("mode.debug", "mode.release")

add_requires("raylib", { system = false })

target("ripples")
    set_kind("binary")
    add_files("src/*.c")
    add_includedirs("src/")
    add_headerfiles("src/rH.h")

    add_packages("raylib")

