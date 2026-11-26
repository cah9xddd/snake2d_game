set_project("snake2d_game")
set_version("1.1.0")

add_rules("mode.debug", "mode.release")
set_defaultmode("release")

set_languages("c++20")
set_warnings("allextra")

add_requires("libsdl2", "libsdl2_image")
add_requires("imgui 1.92.x", {configs = {sdl2 = true}})    -- sdl2 platform + sdl_renderer backends

target("snake_game")
    set_kind("binary")
    add_files("src/**.cpp")
    add_includedirs("include", "src")
    add_packages("libsdl2", "libsdl2_image", "imgui")

    if is_plat("windows") then
        add_cxflags("/utf-8")
    end

    -- the game looks for assets/ next to the executable
    after_build(function (target)
        local dst = path.join(target:targetdir(), "assets")
        os.tryrm(dst)
        os.cp(path.join(os.projectdir(), "assets"), dst)
    end)
target_end()
