# Scripts

Todos rodam a partir da raiz do repositório.

| Script | Para que serve |
|---|---|
| `instalar.sh` | Instala compilador, FFmpeg, Python e edge-tts |
| `historia.sh` | Atalho do motor 9:16 |
| `historia-16x9.sh` | Atalho do motor 16:9 |
| `gerar-voz.py` | Narração grátis com edge-tts |
| `verificar-audio.py` | Confere -14 LUFS e true peak |
| `normalizar.py` | Normaliza áudio ou MP4 para o alvo |
| `preparar-i18n.sh` | Copia o projeto PT para pastas EN e ES |

A narração padrão é grátis e não pede chave. O `edge-tts` usa as vozes neurais públicas da Microsoft Edge. Precisa de internet na hora de gerar o MP3.

Se preferir a própria voz, grave um arquivo e pule o `gerar-voz.py`:

```bash
scripts/historia.sh voz projetos/minha-historia gravacao.m4a
```

Serviço pago de clonagem de voz fica de fora de propósito. Se você já tiver um MP3 pronto, é só passar esse arquivo no comando `voz`.
