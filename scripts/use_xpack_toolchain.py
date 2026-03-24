from pathlib import Path

Import("env", "projenv")

ARCH = "rv32ec_zicsr"
ABI = "ilp32e"


def tool(name: str) -> str:
    root = Path(env["PROJECT_DIR"]) / ".xpack-alt" / "xpacks" / ".bin"
    return str(root / name)


def retarget(target_env) -> None:
    target_env.Replace(
        CC=tool("riscv-none-elf-gcc"),
        CXX=tool("riscv-none-elf-g++"),
        LINK=tool("riscv-none-elf-g++"),
        SHLINK=tool("riscv-none-elf-g++"),
        AS=tool("riscv-none-elf-as"),
        AR=tool("riscv-none-elf-ar"),
        GDB=tool("riscv-none-elf-gdb"),
        OBJDUMP=tool("riscv-none-elf-objdump"),
        OBJCOPY=tool("riscv-none-elf-objcopy"),
        RANLIB=tool("riscv-none-elf-ranlib"),
        SIZETOOL=tool("riscv-none-elf-size"),
    )

    for flag in ("-march=rv32ecxw", "-march=rv32ec", f"-march={ARCH}", f"-mabi={ABI}"):
        target_env.ProcessUnFlags(flag)

    target_env.Append(
        ASFLAGS=[f"-march={ARCH}", f"-mabi={ABI}"],
        CCFLAGS=[f"-march={ARCH}", f"-mabi={ABI}"],
        LINKFLAGS=[f"-march={ARCH}", f"-mabi={ABI}"],
    )


retarget(env)
retarget(projenv)
