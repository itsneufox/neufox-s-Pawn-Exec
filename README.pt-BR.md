# neufox's Pawn Exec

[English](README.md) | Português (Brasil)

[![open.mp](https://img.shields.io/badge/open.mp-✔-green.svg)](https://www.open.mp/)
[![SA-MP](https://img.shields.io/badge/SA--MP-✔-green.svg)](https://www.sa-mp.mp/)
[![License](https://img.shields.io/badge/License-GPL--3.0-blue.svg)](LICENSE)
[![Build](https://github.com/itsneufox/neufox-s-Pawn-Exec/actions/workflows/build.yml/badge.svg)](https://github.com/itsneufox/neufox-s-Pawn-Exec/actions/workflows/build.yml)

Uma native pequena que roda um comando pelo shell da máquina do servidor:

```pawn
#include <exec>

exec("echo hello");
```

## Funcionalidades

- Uma native, `exec(const command[])`, que repassa um comando para o shell da máquina
- A mesma biblioteca funciona tanto como plugin clássico de SA-MP quanto como componente de open.mp
- O nome da native e o valor de retorno continuam compatíveis com o plugin original
- Builds para Linux e Windows, x86 e x64. Sem OpenSSL nem outra dependência de runtime

## Instalação

Baixe o arquivo da sua plataforma na página de [Releases](https://github.com/itsneufox/neufox-s-Pawn-Exec/releases), ou compile você mesmo (veja [Compilação](#compilação)).

1. Copie `exec.so` (Linux) ou `exec.dll` (Windows) para a pasta `components/` do servidor no open.mp, ou `plugins/` no SA-MP
2. No SA-MP, adicione `exec` na linha `plugins` do `server.cfg` (`exec.so` no Linux)
3. Copie `include/exec.inc` para `pawno/include` para os seus scripts compilarem com ele

## Uso

```pawn
#include <exec>

public OnGameModeInit()
{
    exec("echo hello");
    return 1;
}
```

`exec` retorna `1` quando o comando foi entregue ao shell, e `0` se não conseguiu ler a string. Ele não devolve o código de saída nem a saída do comando.

A chamada espera o comando terminar, então um comando demorado vai travar o servidor enquanto roda.

O `exec` passa a entrada direto para o shell da máquina, de propósito. Só chame com entrada confiável ou validada explicitamente.

## Compilação

Clone com os submódulos, depois configure e compile com o CMake:

```sh
git clone --recurse-submodules https://github.com/itsneufox/neufox-s-Pawn-Exec.git
cd neufox-s-Pawn-Exec
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
```

Passe `-DEXEC_VERSION=MAJOR.MINOR.PATCH` para trocar a versão padrão
(`1.0.0`). As builds de release usam a versão gerada pelo workflow de release.

Para um servidor Linux de 32 bits, adicione `-DEXEC_BUILD_32BIT=ON` no comando
de configuração.

O plugin é gerado em `build/plugins/exec.so` no Linux ou
`build/plugins/exec.dll` no Windows.

As pastas `omp-sdk` e `samp-sdk` são submódulos do Git. O checkout recursivo dos
submódulos é obrigatório porque o SDK do open.mp tem os próprios submódulos de
dependências.

### CI e releases

Pull requests e pushes na `main` ou `master` compilam artefatos para Linux e
Windows, x64 e x86. Todo checkout usa submódulos recursivos para que as
dependências do SDK estejam disponíveis para o CMake.

As releases são iniciadas manualmente em GitHub Actions → Release. O workflow
recebe uma versão base e um tipo de release (`beta`, `release-candidate`,
`stable` ou `security`) e usa o número de commits do repositório como patch,
gerando uma versão como `v1.0.123`. Cada arquivo traz o plugin e o `exec.inc`,
com um checksum SHA-256:

```text
samp-exec-plugin-{linux|windows}-{x86|x64}-{version}.{tar.gz|zip}
```

Não existem variantes `static` ou `dynssl` para Linux porque este plugin não
linka com OpenSSL nem outro runtime de SSL.

## Licença

Este projeto está licenciado sob a GNU General Public License v3.0. Veja [LICENSE](LICENSE).
