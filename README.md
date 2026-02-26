# **Unique Engine**
> “One owner, total control.”  
> Uma engine 3D em C++ feita com carinho, GL, e alguns segmentation faults no caminho.

---

## 🧠 Sobre
**Unique Engine** é uma engine 3D experimental escrita em **C++ + OpenGL**, com foco em aprendizado, organização de arquitetura, e exploração de conceitos modernos como:

- Ownership real (inspirada em `std::unique_ptr`)
- Design modular
- Cena → Objetos → Componentes
- Renderização moderna com GLFW + GLAD + GLM

Ela nasceu como um projeto pessoal, mas está crescendo em algo cada vez mais sólido.

---

## Tecnologias
- **C++20**
- **CMake**
- **GLFW** (janela, input, contexto OpenGL)
- **GLAD** (loader)
- **GLM** (matemática)
- **OpenGL 4.3 Core**

---

## Features
✔️ Sistema de Application com lifecycle (`onStart`, `onUpdate`, `onShutdown`)  
✔️ Renderer desacoplado + câmera com `lookAt` funcional  
✔️ Sistema de Scene e GameObject  
✔️ Component System (tipo Unity-style)  
✔️ Transform com hierarquia (parent / children)  
✔️ Resource Manager para meshes  
✔️ Renderização de objetos 3D (incluindo cubos / blocks)

❗ E o mais importante:
> Menos dangling pointers a cada commit 🦆

---

## Estrutura do projeto
```
UniqueEngine/
├ src/
│ ├ core/ → Application, Window, Time, Input
│ ├ graphics/ → Renderer, Mesh
│ ├ scene/ → Scene, Camera, GameObject
│ ├ components/ → Transform
│ ├ resources/ → ResourceManager
│ └ tests/ → GameTest, Blocks
├ include/unique
├ assets/
└ CMakeLists.txt
```
---

## 🚀 Como Usar (Quick Start)

1. **Baixe a Release:** Pegue o `.zip` na aba de Releases e extraia na pasta do seu projeto.
2. **Configure seu CMakeLists.txt:**
   No seu projeto, basta linkar a engine usando a função facilitadora:

```cmake
add_executable(MeuJogo main.cpp)
target_link_libraries(MeuJogo PRIVATE unique)
unique_setup_game(MeuJogo) # Isso configura os assets e links automaticamente!
```

3. **Crie seu jogo**

```
#include <unique/application.h>

class MyGame : public Unique::Core::Application 
{
public:
  MyGame() : Application("Meu Primeiro Jogo", 1280, 720) {}
  ~MyGame() override = default;

  void onStart() override 
  {
    // Inicialize sua cena aqui
  }

  void onUpdate(double dt) override 
  {
    // Lógica de jogo e input
  }

  void onShutdown() override 
  {
    // Limpeza final
  }
};

// No seu main.cpp
int main() {
  MyGame *game = new MyGame();
  game->run();

  return 0;
}
```

---

## 🛣️ Roadmap
- [x] Hello World
- [x] Manipulação de janelas
- [x] Renderizador gráfico
- [x] Transform
- [x] Cena e objetos de jogo
- [x] Componentes gráfico
- [ ] Sistema de materiais
- [ ] Shaders customizáveis
- [ ] Texturas
- [ ] Lighting
- [ ] ECS mais robusto
- [ ] Editor (bem no futuro)
- [ ] API mais limpa de gameplay
- [ ] Physics
- [ ] Documentação

---

## Filosofia
> “Se não estiver sob ownership, não é seu.”  
Cada objeto deve ter um dono claro. Nada de ponteiro órfão. Nada de memória perdida.
Se a Unique Engine quebrar, pelo menos saberemos **por quê**.

---

## Easter Eggs
- Nome vem de `std::unique_ptr`
- Toda vez que algo crasha, a engine fica mais forte
- Powered by vontade, café e GLM

---

## 📄 Licença
Este projeto está sob a licença MIT. Isso significa que você pode fazer o que quiser com o código (estudar, modificar, vender), desde que mantenha os créditos originais. É a licença favorita da comunidade para projetos open source e engines.

---
