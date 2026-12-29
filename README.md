# 从零开始的软件光栅器之旅

具体改动可以参考分支

## version 0.1.0

添加了README.md文件

实现了直线绘制算法

## version 0.2.0

添加了简单的3d数学库

## version 0.3.0

完成了MVP变换

## version 0.4.0

裁剪、光栅化和深度测试更新

## version 0.5.0

Implement shader, objloader, mipmap and so on.

## 模型说明

默认入口 `src/main.cpp` 指向 `obj/Elden Ring - Melina_XPS/Melina.obj`。由于该角色模型版权归 FromSoftware / Bandai Namco 所有，仓库**不提交**该模型文件，需自行下载并放到本地对应目录（已在 `.gitignore` 中忽略）：

- **Melina 模型来源：** [Elden Ring - Melina_XPS by Kanbara914 (DeviantArt)](https://www.deviantart.com/kanbara914/art/Elden-Ring-Melina-XPS-909331682)（如用于本项目光栅器，推荐按作者说明从 `original_mesh.7z` 中的 `c2180.ascii` 导出为 `.obj` / `.mtl` 与 `.tga` 贴图）。

仓库自带的示例模型位于 `obj/` 下（`african_head/`、`boggie/`、`diablo3_pose/`、`floor.obj`），如需快速测试可将 `src/main.cpp` 中的模型路径切换至上述目录。