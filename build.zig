const std = @import("std");

pub fn build(b: *std.Build) void {
    const target = b.standardTargetOptions(.{});
    const optimize = b.standardOptimizeOption(.{});

    const exe = b.addExecutable(.{
        .name = "game",
        .root_module = b.createModule(.{
            .target = target,
            .optimize = optimize,
        }),
    });

    exe.root_module.addCSourceFiles(.{
        .files = &.{
            "src/main.c",
        },
        .flags = &.{
            "-std=c23",
            "-Wall",
            "-Werror",
        },
    });

    exe.root_module.link_libc = true;
    // exe.root_module.addIncludePath(b.path("src/include/"));
    exe.root_module.linkSystemLibrary("SDL3", .{});
    exe.root_module.addLibraryPath(.{ .cwd_relative = "/opt/homebrew/lib" });

    const run_cmd = b.addRunArtifact(exe);

    run_cmd.step.dependOn(b.getInstallStep());

    if (b.args) |args| {
        run_cmd.addArgs(args);
    }

    const run_step = b.step("run", "Run the game");
    run_step.dependOn(&run_cmd.step);

    b.installArtifact(exe);
}
