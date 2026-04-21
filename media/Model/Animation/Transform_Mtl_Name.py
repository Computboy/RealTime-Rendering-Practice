import os

# 要写入的固定内容
mtl_content = """# Blender 4.4.3 MTL File: 'None'
# www.blender.org

newmtl MatI_Ride_FengHuang_01b
Ns 0.000000
Ka 1.000000 1.000000 1.000000
Kd 0.800000 0.800000 0.800000
Ks 0.500000 0.500000 0.500000
Ke 1.000000 1.000000 1.000000
Ni 1.500000
d 1.000000
illum 2
map_Kd Unnamed-1.png

newmtl MatI_Ride_FengHuang_01a
Ns 0.000000
Ka 1.000000 1.000000 1.000000
Kd 0.800000 0.800000 0.800000
Ks 0.500000 0.500000 0.500000
Ke 1.000000 1.000000 1.000000
Ni 1.500000
d 1.000000
illum 2
map_Kd Unnamed.png
"""

def overwrite_mtl_files():
    # 获取当前目录文件
    files = os.listdir(".")
    
    # 找所有 .mtl 文件
    mtl_files = [f for f in files if f.lower().endswith(".mtl")]
    
    if not mtl_files:
        print("未找到任何 .mtl 文件。")
        return
    
    # 覆盖写入
    for filename in mtl_files:
        with open(filename, "w", encoding="utf-8") as f:
            f.write(mtl_content)
        print(f"已覆盖写入: {filename}")

    print("全部处理完成。")

if __name__ == "__main__":
    overwrite_mtl_files()
