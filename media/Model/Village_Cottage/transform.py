import os

def delete_tiff_files(folder):
    count = 0
    for filename in os.listdir(folder):
        if filename.lower().endswith((".tif", ".tiff")):
            file_path = os.path.join(folder, filename)
            try:
                os.remove(file_path)
                print(f"✔ 删除成功: {filename}")
                count += 1
            except Exception as e:
                print(f"✘ 删除失败: {filename} | 错误：{e}")

    print(f"\n完成：共删除 {count} 个 TIFF 文件。\n")

if __name__ == "__main__":
    folder = r"E:\Admin\Desktop\OpenGL_FinalProject\media\Model\Village_Cottage"
    delete_tiff_files(folder)
