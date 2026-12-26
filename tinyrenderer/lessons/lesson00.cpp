#include "tgaimage.h"
#include <cmath>
#include <algorithm>
#include <filesystem>
#include <iostream>

struct point2D
{
	double x = 0.0;
	double y = 0.0;
};

void draw(TGAImage& image, point2D start, point2D end , const TGAColor& color)
{
	// 重合端点只画一次，也避免下面两种斜率都出现 0/0。
	if (start.x == end.x && start.y == end.y)
	{
		image.set(static_cast<int>(std::round(start.x)), static_cast<int>(std::round(start.y)), color);
		return;
	}
	if (end.x < start.x) std::swap(start, end);
	// 选变化较大的轴逐格走，另一轴每步最多变一个像素，陡线也能连起来。
	if (std::abs(start.x - end.x) > std::abs(start.y - end.y))
	{
		double k = (start.y - end.y) / (start.x - end.x);
		int x0 = static_cast<int>(std::round(start.x));
		int x1 = static_cast<int>(std::round(end.x));
		for (int i = x0; i <= x1; i++)
		{
			double temp = start.y + k * (i - start.x);
			image.set(i, static_cast<int>(std::round(temp)), color);
		}
	}
	else
	{
		// 以 y 为主轴时重新排序，求的是 dx/dy，竖直线的这个比值正好为 0。
		if (start.y > end.y) std::swap(start, end);
		double k = (start.x - end.x) / (start.y - end.y);
		int y0 = static_cast<int>(std::round(start.y));
		int y1 = static_cast<int>(std::round(end.y));
		for (int j = y0; j <= y1; ++j)
		{
			double x = start.x + k * (j - start.y);
			image.set(static_cast<int>(std::round(x)), j ,color);
		}
	}
};

int main()
{
	// Save lesson images in the project directory, including when launched by the IDE.
	std::filesystem::current_path(std::filesystem::path(LESSON_SOURCE_DIR));
	TGAImage image(100, 100, TGAImage::RGB);
	TGAColor white = { 255 , 255 , 255 , 255 };
	point2D start{25 , 50};
	point2D end{30 , 60};

	draw(image, start, end, white);

	if (!image.write_tga_file("lesson00.tga", false, false)) return 1;
	std::cout << "Saved lesson00.tga in the project directory.\n";
	return 0;
}
