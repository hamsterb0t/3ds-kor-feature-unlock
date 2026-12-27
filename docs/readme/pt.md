[English](../../README.md) · [한국어](ko.md) · [日本語](ja.md) · [简体中文](zh_cn.md) · [繁體中文](zh_tw.md) · [Français](fr.md) · [Deutsch](de.md) · [Italiano](it.md) · [Español](es.md) · **Português** · [Nederlands](nl.md) · [Русский](ru.md)

# 3DS KOR Feature Unlock

As 3DS coreanas vieram sem temas, crachás, ID da Nintendo Network e Miiverse. Esta aplicação ativa tudo isso, com textos em coreano, diretamente na consola.

**[Guia passo a passo](../tutorial/pt.md)**: instalação e utilização, com imagens. A aplicação está em coreano e em inglês.

| Página principal | Concluído |
|---|---|
| ![Main page](../images/main-en.png) | ![Done](../images/done-en.png) |

Capturas feitas numa 3DS coreana real. O ID e a alcunha estão tapados:

| Miiverse no Menu HOME | Definições de temas e crachás | Arranque do Miiverse |
|---|---|---|
| ![Miiverse in the HOME Menu](../images/real-home.png) | ![Themes and badges](../images/real-home-settings.png) | ![Miiverse](../images/real-miiverse.png) |
| **Botão NNID nas Definições da Consola** | **Definições do NNID** | **Comunidades do Miiverse** |
| ![System Settings](../images/real-settings.png) | ![NNID settings](../images/real-nnid.png) | ![Miiverse communities](../images/real-miiverse-communities.png) |

> [!IMPORTANT]
> **Remove primeiro o [Coool Custom Homemenu](https://github.com/cooolgamer/Custom-Homemenu-3DS) e outros mods do Menu HOME ou patches de temas.** Usam a mesma pasta (`luma/titles/000400300000A902`), por isso entram em conflito e o Menu HOME pode deixar de arrancar. Segue [as instruções de desinstalação desse projeto](https://github.com/cooolgamer/Custom-Homemenu-3DS#how-to-uninstall-), mesmo que o tenhas instalado em tempos como CIA.

> [!IMPORTANT]
> **Numa consola coreana não é possível criar um ID novo.** Na nossa consola deu os erros 022-5432 e 022-2402. Cria primeiro uma conta Pretendo em [pretendo.network](https://pretendo.network/account/register) e depois associa-a na consola.

> [!NOTE]
> **No início, é preciso usar o GodMode9 uma única vez.** Numa consola real, as aplicações não conseguem ler os ficheiros de outras aplicações do sistema, como o Menu HOME. Por isso, a aplicação começa com dois passos: **Step 1: Get the system apps** (para NNID e Miiverse) e **Step 2: GodMode9**, que mostra como copiar os ficheiros com o script incluído. O script só lê a memória da consola e escreve as cópias no cartão SD. Por esta ordem, o GodMode9 só é preciso uma vez. Vê a secção 4 do guia.

## O que faz

- **Temas e crachás** no Menu HOME
- **Definições do ID da Nintendo Network** dentro das Definições da Consola
- **Miiverse** no Menu HOME, com desenho. Liga-se à [Pretendo Network](https://pretendo.network), gerida por fãs, e não à Nintendo
- Tudo é criado na tua consola a partir dos ficheiros dela, copiados uma só vez com o GodMode9. As aplicações do sistema em falta vêm diretamente do servidor oficial de atualizações da Nintendo
- Cada função tem o seu próprio botão para ligar e desligar: **Themes**, **Badges**, **NNID and Miiverse**. **Turn everything on** liga as três
- **Remove all patches** remove todos os patches com um só botão. Se outro mod estava a atrapalhar, fica guardado numa pasta de cópia de segurança e nessa altura volta ao seu lugar

## Instalação em resumo

1. Precisas de uma consola **coreana** com o firmware coreano 11.16.0-42K, [Luma3DS](https://github.com/LumaTeam/Luma3DS) 13 ou mais recente e [GodMode9](https://github.com/d0k3/GodMode9) 2.1.1 ou mais recente. (SysNAND ou uma EmuNAND do Luma3DS: a aplicação e o script do GodMode9 usam a NAND em que a aplicação foi iniciada pela última vez e param em qualquer outro firmware. Uma consola mudada para a região coreana também deverá funcionar.)
2. Remove outros mods do Menu HOME (vê acima).
3. Transfere o zip em **Releases** e copia `3ds` e `gm9` para a raiz do cartão SD.
4. Liga a consola mantendo SELECT premido, ativa **Enable game patching** e **Enable loading external FIRMs and modules** e prime START.
5. Para NNID e Miiverse: cria uma conta Pretendo no site, instala o [Nimbus](https://github.com/PretendoNetwork/nimbus) e inicia-o uma vez.
6. Abre **3DS KOR Feature Unlock** no Homebrew Launcher. Para NNID e Miiverse, toca em **Step 1: Get the system apps**: a aplicação transfere até 32 MB do servidor de atualizações da Nintendo (incluindo as Definições da Consola dos EUA, guardadas apenas como ficheiro no cartão SD por causa do banner do ecrã superior com o botão NNID: nunca são instaladas e o ficheiro é apagado depois da cópia). Se só queres temas e crachás, salta este passo.
7. Copia uma vez os ficheiros da consola: liga-a mantendo START premido, escolhe GodMode9, prime HOME e depois **Scripts...** › **kor-feature-unlock**. Desliga a consola.
8. Volta a abrir a aplicação e escolhe **Turn everything on**, ou liga funções isoladas com os botões **Themes: Turn on**, **Badges: Turn on** e **NNID and Miiverse: Turn on**. Depois reinicia a consola.

## O que é alterado

| Onde | O quê | Depois de **Remove all patches** |
|---|---|---|
| Cartão SD, `luma/` | patches e textos em coreano para o Menu HOME, as Definições da Consola e o Miiverse | são removidos e os teus ficheiros anteriores voltam ao seu lugar |
| Cartão SD, `3ds/kor-feature-unlock/source` | cópias dos ficheiros da própria consola, feitas pelo script do GodMode9 | ficam. Podes apagar a pasta, se quiseres |
| Memória da consola (NAND), só com NNID e Miiverse | até sete pequenas aplicações do sistema da consola dos EUA, sem alterações e assinadas pela Nintendo | ficam. Não aparecem em lado nenhum e não fazem mal |

Se o Menu HOME não arrancar: liga a consola mantendo SELECT premido, desativa **Enable game patching** e prime START. Se a consola nem chegar ao Menu HOME, apaga `luma/sysmodules/0004013000008002.ips` num PC.

## Consolas testadas

| Consola | Versão do sistema | Luma3DS | O que foi testado |
|---|---|---|---|
| 3DS de modelo antigo (Coreia) | 11.16.0-42K | 13.5 | **Esta aplicação em si** na SysNAND: Step 1, o passo de cópia no GodMode9 2.1.1 e **Turn everything on**; temas, crachás, definições de NNID com um ID existente, Miiverse com desenho (com Nimbus 2.2.0 e GYTB 1.0). Também se testou ligar e desligar cada função com o respetivo botão, bem como **Remove all patches** |

Os textos da aplicação foram revistos depois destes testes. Os novos textos só foram verificados num emulador.

**Mais nada foi testado numa consola real.** Isto inclui:

- uma EmuNAND, uma consola mudada para a região coreana e a interrupção quando o firmware não é coreano. Para estes três casos só foi executado o script do GodMode9, numa simulação num PC
- os modelos New 3DS e 2DS e outras versões do sistema ou do Luma3DS
- publicar no Miiverse a partir de um jogo

Faz uma cópia de segurança do cartão SD e, se puderes, também da NAND. Se experimentares, abre uma issue para nos contares como correu.

## Sem ficheiros da Nintendo

Nem este repositório nem a transferência contêm programas, imagens ou tipos de letra da Nintendo. (As capturas de ecrã só mostram o aspeto numa consola.) `data/kit.bin` contém os nossos textos em coreano, as nossas alterações de código e uma lista das partes a copiar dos ficheiros da própria consola. Cada ficheiro original é verificado antes de ser usado, e cada resultado depois. Não partilhes os ficheiros criados pela aplicação nem as cópias em `3ds/kor-feature-unlock/source`, e não os anexes a issues.

## Como funciona

Porque é que estas funções estão escondidas nas consolas coreanas, o que cada patch altera e como os ficheiros são criados sem incluir nenhum da Nintendo.

**[Ler como funciona](../how-it-works/pt.md)**

## Para programadores

Vê [docs/BUILD.md](../BUILD.md) (em inglês).

| Pasta | Conteúdo |
|---|---|
| `source/` | a aplicação |
| `data/` | as regras para criar os ficheiros, com os textos em coreano |
| `gm9/` | o script do GodMode9 que copia os ficheiros da consola, criado por `tools/make_gm9.py` |
| `tools/` | cria as regras e prepara o pacote a publicar |
| `tests/` | testes que correm num PC |

## Licença

[MIT License](../../LICENSE). As bibliotecas têm as suas próprias licenças: [THIRD_PARTY.md](../../THIRD_PARTY.md).

Este é um projeto de fãs não oficial. Não é feito nem apoiado pela Nintendo ou pela Pretendo. Nintendo 3DS e Miiverse são marcas da Nintendo. Usa-o por tua conta e risco e guarda uma cópia de segurança.
