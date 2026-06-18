Mouse - movimenta a direcao da camera
Scroll do mouse - aproxima ou afasta o zoom
T - move a camera para frente
G - move a camera para tras
F - move a camera para a esquerda
H - move a camera para a direita
Seta para direita - seleciona o proximo objeto
Seta para esquerda - seleciona o objeto anterior
W - move o objeto para cima
S - move o objeto para baixo
A - move o objeto para a esquerda
D - move o objeto para a direita
I - move o objeto para frente
J - move o objeto para tras
Shift - aumenta a velocidade da transformacao enquanto estiver pressionado
X - rotaciona no eixo X
Ctrl + X - rotaciona no eixo X no sentido contrario
Y - rotaciona no eixo Y
Ctrl + Y - rotaciona no eixo Y no sentido contrario
Z - rotaciona no eixo Z
Ctrl + Z - rotaciona no eixo Z no sentido contrario
] - aumenta a escala do objeto
[ - diminui a escala do objeto
U - diminui o tamanho no eixo X
O - aumenta o tamanho no eixo X
K - diminui o tamanho no eixo Y
L - aumenta o tamanho no eixo Y
, - diminui o tamanho no eixo Z
. - aumenta o tamanho no eixo Z
1 - liga/desliga a luz principal
2 - liga/desliga a luz de preenchimento
3 - liga/desliga a luz de fundo
4 - liga/desliga a luz que acompanha/emula o raio
V - liga/desliga as texturas dos objetos
B - adiciona a posicao, rotacao, escala e tamanho atuais como ponto do caminho
N - inicia ou pausa a animacao do caminho do objeto selecionado
M - limpa todos os pontos do caminho do objeto selecionado
P - inicia ou para a animacao de todos os objetos que possuem caminho valido
= - aumenta a velocidade da animacao do objeto selecionado
- - diminui a velocidade da animacao do objeto selecionado
Q - mostra no terminal as informacoes atuais do objeto selecionado
Esc - fecha o programa

Objetos:
https://www.cgtrader.com/items/6125663/download-page <Gumplas>
https://sketchfab.com/3d-models/victory-gundam-league-militare-weapons-set-e249831b129d473a9f43f1b0373ebbd9  <Bazuca>
Fiz eu mesmo no blender.<Tiro e Trajetoria>
https://freestocktextures.com/ <Texturas>
https://www.cgtrader.com/free-3d-models/exterior/landscape/ground-on-base-pbr <base 3d. Acabei nao usando mas usei a textura de chao>

Ref:
// https://learnopengl.com/
// https://stackoverflow.com/questions/60152586/how-to-mix-diffuse-value-kd-with-texture-map-kd-while-loading-wavefront-file
// https://github.com/melfm/openGL-shading-texture/blob/master/Shading%26Texture/SquareShift/model.cpp
// https://hbatagelo.github.io/cg/viewer4.html
// https://github.com/McNopper/OpenGL
// https://community.khronos.org/t/mtl-file-to-opengl/60673
// https://www.tapatalk.com/groups/nendowingsmirai/wavefront-mtl-file-format-info-t1723.html
// https://stackoverflow.com/questions/28525308/normal-mapping-gone-horribly-wrong/28541305#28541305
// https://www.songho.ca/opengl/gl_obj.html
// https://community.khronos.org/t/loading-obj-and-mtl-files/61921/4
// PDFs da materia... (Nao tem link pra isso)

Rodar:
cmake -S . -B build -G "MinGW Makefiles"
cmake --build build
.\build\gb.exe
