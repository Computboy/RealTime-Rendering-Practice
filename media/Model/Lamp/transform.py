from PIL import Image, ImageSequence
from pathlib import Path

# 使用当前工作目录（最稳）
current_dir = Path.cwd()

print(f"Working directory: {current_dir}")

# 输出目录
output_dir = current_dir / "png"
output_dir.mkdir(exist_ok=True)

tiff_files = list(current_dir.glob("*.tif")) + list(current_dir.glob("*.tiff"))

if not tiff_files:
    print("❌ 当前目录没有找到 TIFF 文件")
else:
    for tiff_file in tiff_files:
        try:
            with Image.open(tiff_file) as img:
                if getattr(img, "n_frames", 1) > 1:
                    for i, frame in enumerate(ImageSequence.Iterator(img)):
                        frame = frame.convert("RGB")
                        out = output_dir / f"{tiff_file.stem}_{i+1}.png"
                        frame.save(out)
                else:
                    img = img.convert("RGB")
                    out = output_dir / f"{tiff_file.stem}.png"
                    img.save(out)

                print(f"✅ Converted: {tiff_file.name}")

        except Exception as e:
            print(f"❌ Failed: {tiff_file.name} -> {e}")

print("🎉 转换完成")
