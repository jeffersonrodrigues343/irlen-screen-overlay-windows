# Irlen Overlay WinAPI

Utilitario nativo para Windows que escurece toda a tela e deixa apenas um recorte visivel.

## Recursos
- Overlay preto full-screen com recorte transparente.
- Modo manual (retangulo fixo com ajuste por atalho).
- Modo automatico (segue janela ativa desmaximizada).
- Configuracao por `config.ini`.

## Atalhos padrao
- `Ctrl + Alt + O`: ligar/desligar overlay.
- `Ctrl + Alt + M`: alternar entre `manual` e `auto`.
- Manual (com overlay ligado):
  - `Ctrl + Alt + Shift + seta`: move recorte.
  - `Ctrl + Alt + Shift + I/K`: aumenta/diminui altura.
  - `Ctrl + Alt + Shift + L/J`: aumenta/diminui largura.

## Build (CMake + Visual Studio)
```powershell
cd c:\irlen-overlay-winapi
cmake -S . -B build
cmake --build build --config Release
```

Executavel gerado em `build/Release/irlen_overlay.exe`.

## Uso
1. Copie/ajuste `config.ini` ao lado do executavel (ou rode no diretorio do projeto).
2. Execute `irlen_overlay.exe`.
3. Use os atalhos para ligar, alternar modo e ajustar recorte.

## Checklist de validacao
- Alternancia manual/auto sem roubar foco da janela ativa.
- Seguimento estavel de janela desmaximizada no modo automatico.
- Ajustes de recorte em tempo real no modo manual.
- Baixo uso de CPU em idle e em auto.
