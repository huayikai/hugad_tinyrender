#pragma once

#include "support.h"
#include "model.h"

// 复用你已在 exercise.cpp 中完成的坐标转换，不必重复填写。
inline point2D world_to_screen(const point3D& p, int width, int height)
{
    point2D result;
    result.x = (p.x + 1) * (width - 1) / 2;
    result.y = (p.y + 1) * (height - 1) / 2;
    return result;
}

// 使用相对文件名读取，兼容中文项目路径和不同的 IDE 工作目录。
// 本课只加载主模型，不包括单独的眼球网格。
inline Model load_lesson_model()
{
    const auto previous_dir = std::filesystem::current_path();
    std::filesystem::current_path(std::filesystem::path(LESSON_PROJECT_DIR));
    try
    {
        const std::string filename = "obj/african_head/african_head.obj";
        if (!std::filesystem::exists(filename))
            throw std::runtime_error("Model file not found: " + filename);

        Model model(filename);
        if (model.nverts() == 0 || model.nfaces() == 0)
            throw std::runtime_error("Model contains no vertices or triangles.");

        std::filesystem::current_path(previous_dir);
        return model;
    }
    catch (...)
    {
        std::filesystem::current_path(previous_dir);
        throw;
    }
}
