# Como funciona o 3DS KOR Feature Unlock

[English](en.md) · [한국어](ko.md) · [日本語](ja.md) · [简体中文](zh_cn.md) · [繁體中文](zh_tw.md) · [Français](fr.md) · [Deutsch](de.md) · [Italiano](it.md) · [Español](es.md) · **Português** · [Nederlands](nl.md) · [Русский](ru.md)

Esta página explica o que a aplicação altera realmente e porque é necessária cada alteração. Não precisas dela para usar a aplicação. Para isso, vê o [guia](../tutorial/pt.md).

Termos usados aqui:

- **ID de título**: o número de um programa da consola. O do Menu HOME coreano é `000400300000A902`.
- **RomFS**: os ficheiros de dados de um programa, como textos, imagens e disposições dos ecrãs.
- Os **endereços**, como `0x00280BDC`, são sítios no código do programa (`code.bin`) tal como está na memória, onde o código começa em `0x00100000`. Num ficheiro de patch (`code.ips`), o mesmo sítio tem esse endereço menos `0x100000`.

## 1. A ideia em poucas palavras

O firmware coreano foi feito a partir do mesmo código-fonte que os outros. A maior parte do código e os ecrãs dos temas, dos crachás, do ID da Nintendo Network (NNID) e do Miiverse continuam lá dentro. Estão desligados de três maneiras:

1. **Uma verificação da região.** O número de região da Coreia é 5. O código diz "se a região for 5, esconde este botão".
2. **Textos vazios.** Os ficheiros de texto coreanos têm as entradas destas funções, mas não há nada escrito nelas.
3. **Aplicações do sistema em falta.** As definições do NNID e o Miiverse são programas separados que nunca foram lançados para a Coreia.

Por isso, a aplicação não acrescenta funções novas. Inverte as verificações, preenche os textos vazios e instala os programas em falta.

## 2. Como se altera um programa sem escrever nele

O Menu HOME e as Definições da Consola que estão na memória da consola (NAND) **nunca são alterados**. O [Luma3DS](https://github.com/LumaTeam/Luma3DS) aplica as alterações sempre que um programa é carregado:

| Ficheiro no cartão SD | O que o Luma3DS faz com ele | Definição do Luma3DS |
|---|---|---|
| `luma/titles/<ID de título>/code.ips` | altera alguns bytes do código na memória | Enable game patching |
| `luma/titles/<ID de título>/romfs/...` | entrega este ficheiro ao programa quando ele pede o seu próprio ficheiro com esse nome (LayeredFS) | Enable game patching |
| `luma/sysmodules/<ID de título>.ips` | o mesmo que `code.ips`, para um módulo do sistema que arranca com a consola | Enable loading external FIRMs and modules |

Se os ficheiros forem apagados ou a definição for desativada, volta a ser executado o programa original.

Um patch só serve para uma versão de um programa, porque os endereços mudam em cada versão. Por isso, a aplicação verifica primeiro as versões e não continua se alguma for diferente:

| Programa | ID de título | Versão |
|---|---|---|
| Menu HOME | `000400300000A902` | 15361 |
| Definições da Consola | `0004001000027000` | 7168 |
| o ecrã de início de sessão do Miiverse | `000400300000E302` | 22530 |
| NS, o módulo que inicia os programas | `0004013000008002` | 23553 |

## 3. Temas

São alteradas quatro instruções do Menu HOME.

**O botão.** A janela das definições do Menu HOME tem um grupo com o botão dos temas. Numa consola coreana, uma animação esconde esse grupo: o fotograma 1 significa escondido e o fotograma 0 significa visível. Em `0x00280BDC`, o número 1 passa a 0.

**O sítio dos temas.** Os temas são guardados no cartão SD, numa pasta "ExtData" com um número. A função em `0x00220944` dá o número da região: `2CC` para o Japão, `2CD` para os EUA, `2CE` para a Europa e 0 para todas as outras regiões. Com 0, o menu de temas funciona, mas usa uma pasta que nenhum outro programa conhece. Três instruções (`0x00220948`, `0x0022094C`, `0x0022095C`) fazem com que seja `2CF`. É o número que o [Anemone3DS](https://github.com/astronautlevel2/Anemone3DS) usa para consolas coreanas, por isso os temas que instalares com ele aparecem no Menu HOME.

**Os textos.** Dos 589 textos do Menu HOME coreano, 147 estão vazios. A aplicação preenche-os em coreano.

## 4. Crachás

O ecrã dos crachás está completo no Menu HOME coreano, e o seu botão aparece quando há dados de crachás no cartão SD (ExtData `14D1`). O que falha é uma verificação em `0x0026F524`: compara o NNID do ficheiro de crachás com o NNID da consola. Se forem diferentes, **todos os crachás são retirados**. Uma consola sem NNID tem o número 0, por isso os crachás com outro número nunca coincidem.

É alterada uma instrução (`0x0026F54C`), para que o resultado seja sempre "iguais".

É também por isso que o guia te avisa sobre desligar os crachás: o Menu HOME original volta então a fazer esta verificação e retira os crachás se os números forem diferentes.

## 5. NNID e Miiverse

Esta é a parte maior. São alterados quatro programas da consola coreana e quatro da consola americana.

### 5.1 As aplicações do sistema em falta

Faltam sete títulos do sistema numa consola coreana. A aplicação obtém os dos EUA no servidor de atualizações da Nintendo, o mesmo de onde as consolas recebem as suas atualizações:

| ID de título | O que é | Tamanho |
|---|---|---|
| `000400100002C000` | definições do NNID | 5,0 MB |
| `0004001B00018002` | páginas das definições do NNID | 3,1 MB |
| `0004001B00018102` | páginas que o Miiverse mostra sem ligação | 0,9 MB |
| `0004001B00018202` | letras (tipos de letra) que ambos usam | 12,0 MB |
| `000400300000BD02` | Miiverse | 4,9 MB |
| `0004003000008B02` | publicar no Miiverse a partir de um jogo | 1,2 MB |
| `000400300000F602` | o quadro de desenho | 0,8 MB |

- São instalados **sem alterações**. Estão assinados pela Nintendo, e a consola verifica as assinaturas tal como numa atualização.
- A aplicação conhece o SHA-256 da lista de conteúdos (TMD) de cada título. Tudo o que for diferente é recusado antes de ser instalado.
- A aplicação comunica com o servidor através de um pequeno código HTTP próprio, em vez do serviço HTTP da consola. O [Nimbus](https://github.com/PretendoNetwork/nimbus) altera esse serviço para que os endereços da Nintendo levem à Pretendo e, com ele, o servidor de atualizações não seria encontrado.
- As Definições da Consola dos EUA (`0004001000021000`) também são transferidas, mas apenas guardadas como ficheiro. É retirada delas uma imagem (vê 5.3) e depois o ficheiro é apagado. Nunca são instaladas.

### 5.2 Menu HOME: o botão do Miiverse

Com todas as funções ligadas, o patch do Menu HOME tem 233 registos de 4 bytes: 4 para os temas, 1 para os crachás e 228 para o Miiverse. São precisos tantos porque não se trata só de contornar uma verificação: para a Coreia também faltam pequenos pedaços de código:

- O botão na parte de baixo e o seu equivalente na janela por cima de um jogo em pausa estão escondidos. Estas verificações são invertidas.
- Duas tabelas dizem que programa pertence a que botão (`0x002254CC` e `0x0021E0CC`). A coluna da Coreia recebe os números dos programas dos EUA para o Miiverse, as publicações e as definições do NNID.
- Não havia código para tocar no botão, premir A sobre ele, chegar a ele com o botão direcional nem mostrar a imagem no ecrã superior. A aplicação põe pequenos pedaços de código novo por cima de funções que nunca são chamadas no Menu HOME coreano (entre `0x00221F34` e `0x002222F0`). O espaço livre no fim do programa não pode ser usado: o Luma3DS põe lá o seu próprio código.
- O Menu HOME guarda um número que indica o que está a abrir. O número usado para o Miiverse (`0xD8`) também é usado pelo atalho para as **definições da consola** nas definições do Menu HOME. Por isso, o botão do Miiverse deixa uma marca na memória, e o código novo só é executado se a marca lá estiver. Sem ela, é executado o código original, sem alterações.

### 5.3 Definições da Consola: o quinto botão

As Definições da Consola têm uma disposição com quatro botões e outra com cinco. O ficheiro que descreve a primeira página diz cinco, mas, para a Coreia, o código volta a pôr quatro. A aplicação desfaz isso:

| Endereço | Antes | Depois |
|---|---|---|
| `0x00231C54` | 4 botões | 5 botões |
| `0x00231D34` | disposição `Top_D_01` | disposição `Top_D_02` |
| `0x00270D78` | quinto botão sem nome | o seu nome |
| `0x001D0F18` | abre o título `2C200`, que nunca foi lançado | abre `2C000`, as definições do NNID dos EUA |
| `0x0019C058` | precisa de um contrato mais recente | vê 5.5 |

O ecrã superior do Menu HOME também mostra um pequeno modelo das Definições da Consola com os seus botões. O Luma3DS não consegue substituir esta imagem (está numa parte chamada ExeFS). Por isso, o Menu HOME é alterado para abrir `banner_mset.bin` a partir do cartão SD, só para este programa. Se o ficheiro não existir, usa o original. A aplicação cria o ficheiro a partir do modelo dos EUA, com cinco botões, e da imagem do título em coreano da tua própria consola.

### 5.4 NS: iniciar o programa certo

Os programas chamam-se uns aos outros por um número curto (AppID), por exemplo `117` para o Miiverse. Quando a consola arranca, o módulo NS cria uma tabela que diz que título corresponde a que número. Para a Coreia, os números do Miiverse e das publicações levam aos títulos japoneses, que não existem na consola. São alteradas quatro instruções para que seja lida, em vez disso, a coluna dos EUA (`luma/sysmodules/0004013000008002.ips`).

### 5.5 Os programas dos EUA: língua coreana

Os programas dos EUA esperam uma consola americana. Executados numa coreana, procuram ficheiros em coreano que não têm. Os seus patches são pequenos:

- **De onde vêm as páginas.** As páginas estão em títulos de dados separados que o Luma3DS não consegue alterar. Os programas passam a procurá-las no seu próprio RomFS (`file:///rom:/`), onde o LayeredFS pode acrescentar ficheiros. Uma lista de endereços permitidos no programa é alterada da mesma forma. Depois, a aplicação põe lá as páginas, com textos em coreano.
- **O contrato.** Os programas pedem a versão 1.2 ou 1.3 do contrato de rede da Nintendo. Uma consola coreana só consegue guardar "versão 1.0 aceite". Sem alteração, voltariam a perguntar de cada vez e não se ligariam. Agora, os programas pedem a 1.0. Se nunca aceitaste o contrato, continuam a perguntar-te.
- **O tipo de teclado.** Para um ID e uma palavra-passe, os programas pedem os tipos de teclado 4 e 5, que o teclado coreano recusa. Recebem o tipo 3, o dos endereços de e-mail. As verificações do ID e da palavra-passe mantêm-se, e a palavra-passe continua escondida.
- **A data na parte de cima.** O tipo de letra dos EUA não tem letras coreanas, por isso o dia da semana ficava vazio. Agora, os programas usam o tipo de letra coreano da tua consola.

**Dois programas sem LayeredFS.** No quadro de desenho (`F602`) e no ecrã de início de sessão (`E302`, que já existe na consola coreana), o Luma3DS não encontra os sítios de que precisa para o LayeredFS, e estes programas param quando há uma pasta `romfs`. Nestes dois, os textos em coreano estão dentro do próprio `code.ips`, com um pequeno pedaço de código que os põe no lugar dos que estão vazios ou em inglês.

### 5.6 Nimbus

O Miiverse foi encerrado em 2017. A [Pretendo Network](https://pretendo.network), mantida por fãs, oferece um substituto, e o Nimbus faz a consola ligar-se a ele. O Nimbus também tem um `code.ips` para o Miiverse, mas o Luma3DS só lê um por título. Por isso, a aplicação **combina** os dois:

- Os registos iguais são guardados uma só vez.
- Se ambos quiserem alterar o mesmo sítio de formas diferentes, a aplicação interrompe o trabalho e avisa-te.
- O ficheiro do Nimbus é guardado como `nimbus_original.ips` e reposto por **Remove all patches**.
- Se uma versão posterior do Nimbus substituir o ficheiro combinado, a aplicação deteta-o e pede-te que ligues a função outra vez.

### 5.7 Letras coreanas para páginas web

O Miiverse e as definições do NNID são, em parte, páginas web, e o seu navegador só lê tipos de letra TrueType. O tipo de letra dos EUA não tem letras coreanas, e não nos é permitido incluir um que as tenha. O tipo de letra coreano do sistema da consola é feito de imagens: cada letra é uma pequena imagem de 24 × 26 pontos em 16 tons de cinzento.

A aplicação transforma estas imagens em contornos. Um ponto cinzento torna-se um quadrado preenchido em parte, do lado do seu vizinho mais escuro, e é traçado o limite da área preenchida. O resultado é um tipo de letra TrueType de 1,6 MB. (As páginas recusam tipos de letra com mais de cerca de 2,6 MB.) Todas as consolas com o mesmo tipo de letra do sistema obtêm exatamente o mesmo ficheiro, por isso o seu SHA-256 também é verificado.

## 6. Sem ficheiros da Nintendo: as regras de construção

Os ficheiros acabados contêm textos e disposições da Nintendo, por isso não podem ser partilhados. Em vez disso, a aplicação tem `data/kit.bin` (149 KB), uma lista de regras de construção para 276 ficheiros. Cada regra é uma sequência de passos de dois tipos:

```
copiar    200 bytes do ficheiro A da tua consola, a partir da posição 1000
inserir   "테마 변경"                                (texto nosso)
copiar    o resto do ficheiro A
```

A aplicação lê o original da tua consola, verifica o seu SHA-256, segue os passos e verifica o SHA-256 do resultado. Assim, cada consola obtém exatamente os ficheiros que foram testados, ou um erro claro. `tools/make_kit.py` descreve o formato.

## 7. Porque é preciso o GodMode9 uma vez

Uma consola real só deixa uma aplicação ler os seus próprios ficheiros. Se uma aplicação pedir o RomFS do Menu HOME, a resposta é o erro `D9004676`. (Os emuladores não verificam isto.) O [GodMode9](https://github.com/d0k3/GodMode9) é executado antes de o sistema arrancar e pode ler tudo.

Por isso, o script `gm9/kor-feature-unlock.gm9` copia cerca de 7 MB para `3ds/kor-feature-unlock/source/`. Só lê a NAND e só escreve nessa pasta. Antes disso, verifica se o Menu HOME coreano está lá.

Uma consola pode ter dois sistemas, SysNAND e EmuNAND. A aplicação deixa um pequeno ficheiro (`emunand`) se foi iniciada numa EmuNAND. O script procura-o e lê a partir do mesmo sistema. Se o Menu HOME coreano não estiver lá, procura no outro sistema e nas outras EmuNAND. Não olha para a região em `SecureInfo_A`: uma consola mudada para a região coreana mantém aí a antiga, e o Luma3DS faz o sistema ler `SecureInfo_C`.

## 8. Ordem do trabalho

1. Verificar as versões, o espaço livre e o Nimbus.
2. Instalar os títulos do sistema em falta (só para NNID e Miiverse).
3. Criar todos os ficheiros em `3ds/kor-feature-unlock/new/` e verificar cada um. Se algo falhar aqui, nada mudou em `luma/`.
4. Mover para `3ds/kor-feature-unlock/backup/` o que, em `luma/`, ocupar o lugar das pastas novas e depois pôr lá estas pastas.
5. Se não for possível mover alguma coisa, retirar o que já tinha sido movido e repor os ficheiros antigos.

Todas as pastas que a aplicação cria contêm `kor-feature-unlock.txt`. O único ficheiro fora de uma pasta dessas, o patch do NS, é reconhecido pelo conteúdo. Ao remover os patches, só isto é apagado, nunca os ficheiros de outro mod. `log.txt` diz o que foi feito.

**Porque é que o Menu HOME tem sete patches.** Um título só pode ter um `code.ips`, mas há três funções, cada uma com o seu próprio botão. Por isso, o kit tem um patch já pronto para cada uma das sete combinações.

## 9. O que fica e como voltar atrás

**Remove all patches** retira tudo o que a aplicação criou em `luma/` e repõe o que lá estava. Os sete títulos dos EUA ficam na NAND, mas já nada leva a eles.

Se o Menu HOME não arrancar, mantém SELECT premido enquanto ligas a consola e desativa **Enable game patching**. As alterações estão só no cartão SD, por isso os programas originais voltam a ser executados de imediato.

## 10. Limites

- Só para o firmware coreano 11.16.0-42K. Outra versão tem outros endereços.
- Não é possível criar um NNID novo numa consola coreana. A aplicação só permite associar um que já exista.
- O que foi testado numa consola real, e o que não foi, está no [README](../../README.md#what-has-been-tested).
