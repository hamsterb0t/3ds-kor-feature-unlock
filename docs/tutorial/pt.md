# 3DS KOR Feature Unlock

[한국어](ko.md) · [English](en.md) · [日本語](ja.md) · [简体中文](zh_cn.md) · [繁體中文](zh_tw.md) · [Français](fr.md) · [Deutsch](de.md) · [Italiano](it.md) · [Español](es.md) · **Português** · [Nederlands](nl.md) · [Русский](ru.md)

As 3DS coreanas vieram sem temas, crachás, ID da Nintendo Network e Miiverse. Esta aplicação ativa tudo isso, com textos em coreano, diretamente na consola.

![Turn everything on](../images/main-en.png) ![Done](../images/done-en.png)

- **Temas e crachás** no Menu HOME
- **Definições do ID da Nintendo Network** dentro das Definições da Consola
- **Miiverse** no Menu HOME, com desenho. Liga-se à Pretendo Network, mantida por fãs, e não à Nintendo
- Não é preciso PC. A aplicação cria tudo a partir dos ficheiros da tua própria consola e obtém as aplicações do sistema em falta no servidor oficial de atualizações da Nintendo
- Cada função liga-se e desliga-se à parte, e um botão remove todos os patches

## 1. O que é preciso

- Uma 3DS ou 2DS **coreana**. A aplicação não altera consolas de outras regiões
- **Luma3DS 13 ou mais recente** (custom firmware). Se ainda não o tens, segue primeiro [3ds.hacks.guide](https://3ds.hacks.guide/)
- **GodMode9** em `luma/payloads`. Já o tens se seguiste [3ds.hacks.guide](https://3ds.hacks.guide/)
- A versão mais recente do sistema (11.16.0-42K)
- 24 MB livres no cartão SD
- Para NNID e Miiverse, também: Wi-Fi, cerca de 36 MB livres na consola, [Nimbus](https://github.com/PretendoNetwork/nimbus/releases) e uma conta Pretendo

## 2. Remove primeiro outros mods do Menu HOME

**Usas [Coool Custom Homemenu](https://github.com/cooolgamer/Custom-Homemenu-3DS) ou outro patch de temas para consolas coreanas? Remove-o antes de começar.** Ambos usam a mesma pasta, `luma/titles/000400300000A902`. Juntos entram em conflito e o Menu HOME pode deixar de arrancar.

1. Abre [How to uninstall ?](https://github.com/cooolgamer/Custom-Homemenu-3DS#how-to-uninstall-) na página desse projeto.
2. Método habitual: apaga a pasta que copiaste, `luma/titles/000400300000A902`.
3. Se o instalaste como CIA no passado, segue a parte CIA dessa página. Nesse caso, só um script do GodMode9 pode repor o Menu HOME original.

Se te esqueceres, a aplicação deteta os outros ficheiros e avisa-te. Se continuares, move-os para `3ds/kor-feature-unlock/backup` e desliga esse mod. Com **Remove all patches**, o mod volta ao seu lugar.

![Remove primeiro outros mods do Menu HOME](../images/warning-en.png)

## 3. Copia a aplicação e configura o Luma3DS

1. Desliga a consola e põe o cartão SD no PC. Transfere `3ds-kor-feature-unlock-v1.4.zip` da página Releases, extrai-o e copia as pastas `3ds` e `gm9` para a raiz do cartão SD.
2. Volta a pôr o cartão SD na consola. **Mantém SELECT premido** enquanto ligas a consola.
3. No menu do Luma3DS, ativa **Enable game patching** e **Enable loading external FIRMs and modules** e prime START para guardar.

## 4. Da primeira vez: aplicações do sistema e depois o GodMode9

Uma consola real não deixa as aplicações lerem os ficheiros de outras aplicações do sistema, como o Menu HOME. Por isso, o GodMode9 copia-os uma vez para o cartão SD. Até lá, a aplicação mostra apenas os botões desta secção. Segue estes passos por ordem: assim só precisas do GodMode9 uma vez.

![Step 1: Get the system apps](../images/prep-en.png)

1. Abre o Homebrew Launcher e inicia o **3DS KOR Feature Unlock**. Para NNID e Miiverse, toca em **Step 1: Get the system apps** e depois em **Continue**: a aplicação transfere até 32 MB de aplicações do sistema do servidor da Nintendo e instala-as (é preciso Wi-Fi). Se só queres temas e crachás, podes saltar este passo.
2. Fecha a aplicação. Desliga a consola. **Mantém START premido** enquanto a ligas e escolhe **GodMode9** no menu do Luma3DS.
3. Prime o **botão HOME**, escolhe **Scripts...** e depois **kor-feature-unlock**. Confirma com A.
4. Se o GodMode9 pedir permissão para escrever no cartão SD, prime os botões que ele mostra. O script nunca precisa de permissão para escrever na memória da consola (SysNAND): se o GodMode9 a pedir, cancela.
5. Quando aparecer **Done.**, prime A. Prime outra vez o botão HOME e escolhe **Poweroff system**.
6. Liga a consola e abre a aplicação. Agora já mostra os botões das secções 5 e 6.

![Da primeira vez: aplicações do sistema e depois o GodMode9](../images/gm9-en.png)

O script só lê a memória da consola. Escreve cerca de 7 MB de cópias em `3ds/kor-feature-unlock/source`, no cartão SD. A aplicação compara cada cópia com o original antes de a usar.

Se saltares o passo das aplicações do sistema e ativares o NNID e o Miiverse mais tarde, a aplicação instala-as nessa altura. Depois, pede-te que executes o script mais uma vez. Volta também a executar o script depois de uma atualização do sistema. 

A aplicação e o script só funcionam no firmware coreano. Se usares uma EmuNAND, abre a aplicação nela uma vez antes de executar o script: assim, o script copia a partir da EmuNAND. Uma consola mudada para a região coreana também deverá funcionar. A SysNAND e a EmuNAND partilham a pasta `luma`. Para NNID e Miiverse, mantém também a SysNAND na versão mais recente do sistema: uma mais antiga pode não arrancar com estes patches. As Definições da Consola dos EUA não são instaladas. A aplicação só as guarda como ficheiro no cartão SD, por causa do banner, e apaga esse ficheiro depois da cópia.

## 5. Temas e crachás

1. Abre o Homebrew Launcher e inicia o **3DS KOR Feature Unlock**.
2. Toca em **Themes: Turn on** e depois em **Continue**. Demora alguns segundos. Para os crachás, faz o mesmo com **Badges: Turn on**.
3. Toca em **Restart the console**.
4. Abre as definições do Menu HOME (em cima, à esquerda). O menu de temas já lá está.

A loja de temas da Nintendo está fechada. Instala os teus próprios temas com o [Anemone3DS](https://github.com/astronautlevel2/Anemone3DS/releases) e os teus crachás com o [GYTB](https://github.com/MechanicalDragon0687/GYTB/releases). O GYTB precisa de um ID da Nintendo Network associado.

## 6. Tudo, com NNID e Miiverse

> **Numa consola coreana não é possível criar um ID novo.** Experimentámos numa consola real e deu os erros 022-5432 e 022-2402. Cria a conta no site [pretendo.network](https://pretendo.network/account/register) e, na consola, limita-te a associá-la.

1. Cria uma conta Pretendo em [pretendo.network](https://pretendo.network/account/register). Faz isto pessoalmente e nunca dês a tua palavra-passe a ninguém.
2. Instala o [Nimbus](https://github.com/PretendoNetwork/nimbus/releases), abre-o uma vez, escolhe **Pretendo** e deixa-o terminar.
3. Inicia o **3DS KOR Feature Unlock**, toca em **Turn everything on** e depois em **Continue**.
4. Espera. Demora alguns minutos. Não desligues a consola.
5. Toca em **Restart the console**.
6. Abre as Definições da Consola, toca no botão do ID da Nintendo Network, escolhe `만들어 둔 ID 등록` (associar um ID existente) e introduz os dados da tua conta.
7. Abre o Miiverse com o ícone verde no Menu HOME.

**Se aparecer o erro 022-5432 ao associar a conta ou ao abrir o Miiverse,** experimenta isto: muda para **Nintendo** no Nimbus e abre uma vez a Nintendo eShop. Não faz mal se a eShop mostrar um erro. Depois volta a **Pretendo** no Nimbus e inicia sessão de novo. Resultou com um utilizador.

O contrato de utilização mostrado durante a configuração vem do servidor da Pretendo. Está disponível em English, Español e Français, mas ainda não em coreano. Depois de uma atualização do Nimbus, a aplicação pode pedir para ativar de novo o NNID e o Miiverse: toca outra vez em **Turn everything on**. Para ativar só o NNID e o Miiverse, toca em **NNID and Miiverse: Turn on** em vez de **Turn everything on**.

## 7. Desligar funções ou remover todos os patches

Quando uma função está ligada, o seu botão mostra **Turn off**. Toca nele, depois em **Continue**, e reinicia: só essa função é desligada. **Remove all patches** desliga tudo e repõe os teus ficheiros anteriores. As aplicações do sistema transferidas do servidor da Nintendo ficam na consola. Não aparecem em lado nenhum e não fazem mal.

Se desligares os crachás e o NNID da consola não for aquele com que os crachás foram obtidos, o Menu HOME retira todos os crachás colocados. Se quiseres manter a disposição, faz antes uma cópia de segurança do ExtData `14D1` com o Checkpoint.

## 8. Se algo correr mal

**O Menu HOME não arranca**  
Desliga a consola. Liga-a com SELECT premido, desativa Enable game patching e prime START. O Menu HOME arranca sem alterações. Depois usa Remove all patches na aplicação.

**A consola nem chega ao Menu HOME**  
Põe o cartão SD num PC e apaga `luma/sysmodules/0004013000008002.ips`.

**Está tudo ativado, mas nada mudou**  
Verifica as duas definições do Luma3DS. A aplicação mostra-as no ecrã superior.

**A aplicação diz que o Menu HOME não é o original**  
Foi instalado um Menu HOME personalizado como CIA. Remove-o primeiro (vê a secção 2).

**A aplicação diz que um ficheiro copiado não é o original**  
Volta a executar o script do GodMode9 (secção 4). Se a mensagem se mantiver, foi substituída uma aplicação do sistema da consola, por exemplo por um Menu HOME personalizado instalado como CIA. Vê a secção 2.

**A aplicação diz que o tipo de letra coreano não é o original**  
Foi instalado outro tipo de letra por cima do coreano da consola, por exemplo um combinado de coreano e japonês. **Keep the current font** cria as letras para as páginas web a partir do tipo de letra existente e não mexe na memória da consola. **Restore the original font** transfere o da Nintendo do servidor de atualizações e instala-o no lugar do outro (requer Wi-Fi, função de teste). Antes, faz uma cópia da NAND e carrega a consola; depois, reinicia-a. Se a aplicação disser para não desligar, deixa a consola ligada e carrega no botão para voltar a instalar o tipo de letra.

**A aplicação diz que transferiu o tipo de letra coreano original**  
O tipo de letra coreano da consola foi substituído ou não pode ser lido. A aplicação guarda o original, do servidor da Nintendo, no cartão SD. O tipo de letra da consola não é alterado. Executa outra vez o script do GodMode9 (secção 4) e toca de novo no mesmo botão da aplicação.

**O GodMode9 mostra Not found in this console**  
Abre primeiro a aplicação e toca em **NNID and Miiverse: Turn on**: isto instala as aplicações do sistema em falta. Depois, executa o script outra vez.

**A transferência falha**  
Verifica o Wi-Fi e o espaço livre e toca outra vez em Turn everything on. Continua com o que falta.

## 9. Consolas testadas

Os testes em consolas reais foram feitos apenas com:

| Consola | Versão do sistema | Luma3DS | O que foi testado |
|---|---|---|---|
| 3DS de modelo antigo (Coreia) | 11.16.0-42K | 13.5 | **Esta aplicação em si**, com o passo de cópia no GodMode9 e Turn everything on: temas, crachás, definições de NNID com um ID existente, Miiverse com desenho. Também foram testados: ligar e desligar cada função com o respetivo botão e Remove all patches. A EmuNAND não foi testada numa consola real |

**Mais nada foi testado numa consola real.** Outras regiões, modelos e versões foram, no máximo, experimentados num emulador ou por simulação. Faz primeiro uma cópia de segurança do cartão SD e, por favor, abre uma issue para nos contares como correu. A reparação automática adicionada na versão 1.1 só foi testada num PC, não numa consola.
