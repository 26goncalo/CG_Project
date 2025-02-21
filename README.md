# Computer Graphics Project

Este projeto é dividido em duas partes principais:

1. **Generator** – Cria modelos (.3d) a partir de primitivas (box, plane, sphere, cone, cylinder, etc.).
2. **Engine** – Visualiza os modelos gerados, carregando-os conforme especificado em um arquivo XML de configuração.

---

## Requisitos

- **C++ Compiler**: GCC, Clang, etc.
- **CMake**: Versão 3.5 ou superior (para projetos que usam CMake).
- **Bibliotecas**: OpenGL, GLUT e GLEW instalados no sistema.

## Como Executar

### 1. Gerando Novos Modelos (Generator)

Navegue até a pasta do generator:

```sh
cd Fase1/src/generator
```

Compile o generator:

```sh
make
```

Execute o generator:

Por exemplo, para gerar um modelo do tipo box:

```sh
./generator box 2 3 box.3d
```

Parâmetros:
- O primeiro argumento indica a primitiva (neste caso, box).
- Os argumentos seguintes especificam os parâmetros da primitiva (por exemplo, 2 e 3 podem representar tamanho e subdivisões).
- O último argumento é o nome do arquivo de saída (neste exemplo, box.3d).

O modelo gerado será salvo na pasta `models/` (certifique-se de que o caminho de saída esteja correto no seu código).

### 2. Visualizando os Modelos (Engine)

Navegue até a pasta de build da engine:

```sh
cd Fase1/src/engine/build
```

Compile a engine:

```sh
make
```

Execute a engine:

```sh
./engine nomedoxml.xml
```

Parâmetros:
- O único argumento é o arquivo XML de configuração, que está localizado na pasta `tests/`.
- Este arquivo XML deve especificar os modelos a serem carregados (os nomes dos arquivos .3d) e as configurações de janela, câmera, etc.

A engine abrirá uma janela utilizando GLUT e exibirá os modelos carregados conforme o arquivo XML.

## Dicas Adicionais

### Limpeza

Para limpar os arquivos compilados, utilize o comando:

```sh
make clean
```

em cada respectiva pasta (generator ou engine/build).

### Configurações

- Verifique se os caminhos definidos no código (por exemplo, para os arquivos XML e modelos) estão corretos.
- Se houver problemas de linkagem ou compilação, certifique-se de que as bibliotecas OpenGL, GLUT e GLEW estão instaladas e corretamente configuradas no seu ambiente.

### Modificações

Ao alterar qualquer arquivo fonte, recompile o projeto utilizando o comando `make` na pasta correspondente.
