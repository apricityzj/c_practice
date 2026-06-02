# C 语言开发环境配置

## 当前行为

- Ctrl+Shift+B：编译并调试
  - 触发调试启动（`workbench.action.debug.start`）
  - 会先执行 `launch.json` 中的 `preLaunchTask`，即多文件编译任务

- F5：编译并运行（不进入调试）
  - 运行任务：`gcc 编译并运行`
  - 编译当前文件所在目录下所有 `.c` 文件并执行生成的程序

- F6：编译并运行单文件
  - 运行任务：`gcc 编译单文件`


## 目录结构

```
c/
├── .vscode/
│   ├── settings.json      # 终端设置
│   ├── tasks.json         # 编译任务
│   └── keybindings.json   # 快捷键绑定
└── project/
    └── xxx/               # 每个项目一个文件夹
        ├── *.c
        ├── *.h
        └── output/
            └── main.exe   # 编译产物
```

## 快捷键

| 快捷键 | 功能 |
|--------|------|
| `Ctrl+Shift+B` | 编译当前文件夹所有 `.c` 并运行 |
| `F5` | 同 `Ctrl+Shift+B` |

## 编译规则

- 打开任意 `.c` 文件，按键触发
- 自动找同目录下所有 `.c` 文件一起编译
- 输出到 `output/main.exe`
- 编译参数：`-std=c17 -Wall -finput-charset=UTF-8 -fexec-charset=UTF-8`

## 中文显示

- 源文件保存为 **UTF-8** 编码
- 终端默认 PowerShell，字体 Microsoft YaHei Mono
- 编译和运行时自动切换 UTF-8 代码页

## 恢复 GDB 调试

1. 在 `tasks.json` 的 gcc 命令中加上 `-g` 参数
2. 重建 `.vscode/launch.json`：

```json
{
    "version": "0.2.0",
    "configurations": [
        {
            "name": "GDB 调试",
            "type": "cppdbg",
            "request": "launch",
            "program": "${fileDirname}\\output\\main.exe",
            "args": [],
            "stopAtEntry": false,
            "cwd": "${fileDirname}",
            "externalConsole": false,
            "MIMode": "gdb",
            "miDebuggerPath": "C:\\msys64\\ucrt64\\bin\\gdb.exe",
            "setupCommands": [
                {
                    "description": "启用整齐打印",
                    "text": "-enable-pretty-printing",
                    "ignoreFailures": true
                }
            ],
            "preLaunchTask": "gcc 编译并运行"
        }
    ]
}
```

3. `keybindings.json` 改回 `[]`（去掉 F5 绑定）
4. 之后 F5 = GDB 调试，Ctrl+Shift+B = 编译运行
