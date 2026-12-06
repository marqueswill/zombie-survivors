#ifndef TEXT_H
#define TEXT_H

#include <string>

#define INCLUDE_SDL
#define INCLUDE_SDL_TTF
#include "GameObject.h"
#include "SDL_include.h"
#include "Timer.h"
#include "components/Component.h"

// Componente que renderiza um texto com uma fonte carregada de arquivo.
// A textura é refeita sempre que algum atributo muda.
class Text : public Component {
   public:
    enum TextStyle { SOLID,
                     SHADED,
                     BLENDED };

    Text(GameObject& associated,
         std::string fontFile,
         int fontSize,
         TextStyle style,
         std::string text,
         SDL_Color color);
    ~Text();

    void Update(float dt);
    void Render();

    void SetText(std::string text);
    void SetColor(SDL_Color color);
    void SetStyle(TextStyle style);
    void SetFontFile(std::string fontFile);
    void SetFontSize(int fontSize);

    // Faz o texto piscar: fica showTime segundos visível e hideTime escondido.
    // showTime <= 0 desliga o efeito.
    void SetBlink(float showTime, float hideTime);

   private:
    void RemakeTexture();

    TTF_Font* font;
    SDL_Texture* texture;

    std::string text;
    TextStyle style;
    std::string fontFile;
    int fontSize;
    SDL_Color color;

    float showTime;
    float hideTime;
    Timer blinkTimer;
    bool visible;
};

#endif
