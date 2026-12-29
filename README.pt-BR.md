# Cyber Speedometer

**Velocímetro para o modo história do GTA VI · Windows x64 · por legal7k**

**Nenhum arquivo da Rockstar Games é distribuído neste repositório ou no download.** O código incluído gera as imagens do painel. Este projeto independente não tem vínculo nem aprovação da Rockstar Games.

[English](README.md) · [Baixar a versão mais recente](https://github.com/legal7k/CyberSpeedometer/releases/latest)

Ao ligar o motor no banco do motorista, o painel aparece no canto inferior direito. A velocidade segue a unidade do jogo. Os números brancos têm sombra durante o dia e brilho azulado à noite. Nove barras entre E e F indicam o combustível. As quatro últimas barras de RPM são vermelhas.

O painel avisa quando há pouco combustível, dano no motor, pneu furado, portas abertas ou porta-malas aberto. O combustível fica laranja com 20% e vermelho com 10%. O alerta do motor fica vermelho com 25% de saúde ou menos. Os limites são estimativas. A escala de 8.000 RPM é fixa. Para ajustar os valores, edite o início de scripts/CyberSpeedometer.luau com o jogo fechado.

O painel some ao usar o celular, entrar em primeira pessoa ou segurar um direcional. Mods de câmera e alguns veículos podem afetar a detecção.

## Instalação

1. Use a versão 1.0.2.1 do jogo com ViceHook e [VISE](https://github.com/letilav0/VISE) 1.2.1, com a interface do VISE ativada. Instale essas dependências separadamente.
2. Feche o jogo e o launcher. Faça um backup da versão anterior.
3. Baixe CyberSpeedometer-v0.2.5-win64.zip em Releases. Extraia o ZIP e copie as pastas plugins e scripts para a pasta do launcher, mantendo a estrutura das subpastas.
4. Abra o jogo e dirija. O QuickRadio é opcional.

Para desinstalar, feche o jogo e remova somente plugins/CyberSpeedometer.asi, scripts/CyberSpeedometer.luau e a pasta scripts/CyberSpeedometer/.

O plugin experimental não tem assinatura digital. Ele lê dados locais do jogo e registra leituras do veículo no log a cada dez segundos. Revise o log antes de compartilhar. A interface é v0.2.5 e o componente nativo continua na v0.2.4.

[Aviso do RadioWheel](LICENSE-RadioWheel.txt) · [Aviso do VISE](LICENSE-VISE.txt)

