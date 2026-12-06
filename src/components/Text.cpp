#include "Text.h"

#include <iostream>

#include "Camera.h"
#include "Game.h"
#include "Resources.h"

Text::Text(GameObject& associated,
           std::string fontFile,
           int fontSize,
           TextStyle style,
           std::string text,
           SDL_Color color)
    : Component(associated),
      font(nullptr),
      texture(nullptr),
      text(text),
      style(style),
      fontFile(fontFile),
      fontSize(fontSize),
      color(color) {
    RemakeTexture();
}

Text::~Text() {
    if (texture != nullptr) {
        SDL_DestroyTexture(texture);
    }
}

void Text::Update(float dt) {
    (void)dt;
}

void Text::Render() {
    if (texture == nullptr) {
        return;
    }

    SDL_Rect clipRect = {0, 0,
                         static_cast<int>(associated.box.w),
                         static_cast<int>(associated.box.h)};

    SDL_Rect dstRect = {static_cast<int>(associated.box.x - Camera::pos.x),
                        static_cast<int>(associated.box.y - Camera::pos.y),
                        clipRect.w,
                        clipRect.h};

    SDL_RenderCopyEx(Game::GetInstance().GetRenderer(), texture, &clipRect, &dstRect,
                     associated.angleDeg, nullptr, SDL_FLIP_NONE);
}

void Text::SetText(std::string text) {
    this->text = text;
    RemakeTexture();
}

void Text::SetColor(SDL_Color color) {
    this->color = color;
    RemakeTexture();
}

void Text::SetStyle(TextStyle style) {
    this->style = style;
    RemakeTexture();
}

void Text::SetFontFile(std::string fontFile) {
    this->fontFile = fontFile;
    RemakeTexture();
}

void Text::SetFontSize(int fontSize) {
    this->fontSize = fontSize;
    RemakeTexture();
}

// Recria a textura com os atributos atuais
void Text::RemakeTexture() {
    if (texture != nullptr) {
        SDL_DestroyTexture(texture);
        texture = nullptr;
    }

    font = Resources::GetFont(fontFile, fontSize);
    if (font == nullptr) {
        return;
    }

    SDL_Surface* surface = nullptr;
    switch (style) {
        case SOLID:
            surface = TTF_RenderText_Solid(font, text.c_str(), color);
            break;
        case SHADED:
            surface = TTF_RenderText_Shaded(font, text.c_str(), color, {0, 0, 0, 255});
            break;
        case BLENDED:
            surface = TTF_RenderText_Blended(font, text.c_str(), color);
            break;
    }

    if (surface == nullptr) {
        std::cerr << "Erro ao renderizar texto: " << TTF_GetError() << std::endl;
        return;
    }

    texture = SDL_CreateTextureFromSurface(Game::GetInstance().GetRenderer(), surface);

    if (texture != nullptr) {
        associated.box.w = surface->w;
        associated.box.h = surface->h;
    } else {
        std::cerr << "Erro ao criar textura do texto: " << SDL_GetError() << std::endl;
    }

    SDL_FreeSurface(surface);
}
