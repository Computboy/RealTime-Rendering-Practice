使用 PowerShell 或 Command Prompt 切换至项目根目录，然后依次执行以下命令：

```bash
cd GL_Practice
cmake --preset x64-debug
cmake --build --preset x64-debug
cd build/Debug
.\GL_Practice
```

## 完成配置 Configuration Finished
> 不复制库文件等，而是将同级目录下另一个项文件夹下的`external/`文件夹下的文件挪用至新项目

1. `CMakeLists`复写，只需重新编写路径即可；
2. `CMakePresets.json`将`vcpkg`改为绝对路径；
3. `.vscode\c_cpp_properties.json`中直接把第三方库路径强行喂给 IntelliSense，避免红线及自动补全功能缺失
