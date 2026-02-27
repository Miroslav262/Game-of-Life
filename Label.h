#pragma once
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <ft2build.h>
#include FT_FREETYPE_H
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <iostream>
#include <map>
#include <string>
#include "shader.h"
#include "InterfaceElement.h"
#include "DEFINES.h"

struct Character {
    unsigned int TextureID;
    glm::ivec2 Size;
    glm::ivec2 Bearing;
    unsigned int Advance;
};

class Label : public InterfaceElement {
private:
    std::map<char, Character> Characters;
    unsigned int VAO, VBO;
    std::string fontPath;
    std::string text;
    float x, y;
    float scale;
    glm::vec3 color;

public:

    // ===================== DRAW =====================
    void drawElement() override
    {
        if (!shader) return;

        shader->use();
        glUniform3f(
            glGetUniformLocation(shader->getID(), "textColor"),
            color.x, color.y, color.z
        );

        glActiveTexture(GL_TEXTURE0);
        glBindVertexArray(VAO);

        float xPos = x;

        for (char c : text)
        {
            auto it = Characters.find(c);
            if (it == Characters.end())
                continue; // безопасно пропускаем отсутствующий символ

            Character& ch = it->second;

            float xpos = xPos + ch.Bearing.x * scale;
            float ypos = y + (ch.Bearing.y - ch.Size.y) * scale;

            float w = ch.Size.x * scale;
            float h = ch.Size.y * scale;

            float vertices[6][4] = {
                { xpos,     ypos + h,   0.0f, 0.0f },
                { xpos,     ypos,       0.0f, 1.0f },
                { xpos + w, ypos,       1.0f, 1.0f },

                { xpos,     ypos + h,   0.0f, 0.0f },
                { xpos + w, ypos,       1.0f, 1.0f },
                { xpos + w, ypos + h,   1.0f, 0.0f }
            };

            glBindTexture(GL_TEXTURE_2D, ch.TextureID);
            glBindBuffer(GL_ARRAY_BUFFER, VBO);
            glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);
            glDrawArrays(GL_TRIANGLES, 0, 6);

            xPos += (ch.Advance >> 6) * scale;
        }

        glBindVertexArray(0);
        glBindTexture(GL_TEXTURE_2D, 0);
    }

    // ===================== CONSTRUCTOR =====================
    Label(
        const std::string& fontPath,
        const std::string& text,
        float x,
        float y,
        float scale,
        glm::vec3 color
    )
        : text(text),
        x(x),
        y(y),
        scale(scale),
        fontPath(fontPath),
        VAO(0),
        VBO(0)
    {
        this->color = glm::vec3(
            color.x / 255.0f,
            color.y / 255.0f,
            color.z / 255.0f
        );

        FT_Library ft;
        if (FT_Init_FreeType(&ft)) {
            std::cerr << "FreeType init failed\n";
            return; // ❗ важно — не продолжаем
        }

        FT_Face face;
        if (FT_New_Face(ft, fontPath.c_str(), 0, &face)) {
            std::cerr << "Font loading failed: " << fontPath << "\n";
            FT_Done_FreeType(ft);
            return; // ❗ не продолжаем
        }

        FT_Set_Pixel_Sizes(face, 0, FONTSIZE);
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

        // ================= LOAD GLYPHS =================
        for (unsigned char c = 0; c < 128; c++)
        {
            if (FT_Load_Char(face, c, FT_LOAD_RENDER)) {
                std::cerr << "Failed to load glyph: " << (int)c << "\n";
                continue;
            }

            unsigned int texture;
            glGenTextures(1, &texture);
            glBindTexture(GL_TEXTURE_2D, texture);

            glTexImage2D(
                GL_TEXTURE_2D,
                0,
                GL_RED,
                face->glyph->bitmap.width,
                face->glyph->bitmap.rows,
                0,
                GL_RED,
                GL_UNSIGNED_BYTE,
                face->glyph->bitmap.buffer
            );

            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

            Character character{
                texture,
                glm::ivec2(face->glyph->bitmap.width,
                           face->glyph->bitmap.rows),
                glm::ivec2(face->glyph->bitmap_left,
                           face->glyph->bitmap_top),
                static_cast<unsigned int>(face->glyph->advance.x)
            };

            Characters.emplace(c, character);
        }

        glBindTexture(GL_TEXTURE_2D, 0);

        FT_Done_Face(face);
        FT_Done_FreeType(ft);

        // ================= VAO / VBO =================
        glGenVertexArrays(1, &VAO);
        glGenBuffers(1, &VBO);

        glBindVertexArray(VAO);
        glBindBuffer(GL_ARRAY_BUFFER, VBO);

        glBufferData(
            GL_ARRAY_BUFFER,
            sizeof(float) * 6 * 4,
            nullptr,
            GL_DYNAMIC_DRAW
        );

        glEnableVertexAttribArray(0);
        glVertexAttribPointer(
            0,
            4,
            GL_FLOAT,
            GL_FALSE,
            4 * sizeof(float),
            (void*)0
        );

        glBindBuffer(GL_ARRAY_BUFFER, 0);
        glBindVertexArray(0);

        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

        // ================= PROJECTION =================
        glm::mat4 projection = glm::ortho(
            0.0f,
            static_cast<float>(WIDTH),
            0.0f,
            static_cast<float>(HEIGHT)
        );

        if (shader) {
            shader->use();
            glUniformMatrix4fv(
                glGetUniformLocation(shader->getID(), "projection"),
                1,
                GL_FALSE,
                glm::value_ptr(projection)
            );
        }
    }

    // ===================== GET SIZE =====================
    glm::vec2 getSize()
    {
        float width = 0.0f;
        float maxAbove = 0.0f;
        float maxBelow = 0.0f;

        for (char c : text)
        {
            auto it = Characters.find(c);
            if (it == Characters.end())
                continue;

            Character& ch = it->second;

            width += (ch.Advance >> 6) * scale;

            float above = ch.Bearing.y * scale;
            float below = (ch.Size.y - ch.Bearing.y) * scale;

            if (above > maxAbove) maxAbove = above;
            if (below > maxBelow) maxBelow = below;
        }

        float height = maxAbove + maxBelow;
        return glm::vec2(width, height);
    }

    // ===================== GET POSITION =====================
    glm::vec3 getPosition() {
        return glm::vec3(x, y, 0.5f);
    }

    void setPosition(glm::vec3 new_position)
    {
        x = new_position.x;
        y = new_position.y;
    }
};