# WebLandsBank
Primeiro Trabalho de Algoritmos II.

# Como executar o programa

## Usando uma maquina Linux

O Programa usa da biblioteca ncurses e para isso necessita de uma maquina linux.

### Usando o WSL
Para roda-lo em uma maquina Windows é necessario o uso de uma maquina virtual. Recomendo o uso do WSL (Subsistema Linux para Windows).

Para ativa-lo é apenas necessario o uso dos seguintes comandos no Windows (com permissão de administrador).

```batch
wsl --install
wsl --set-default-version 2
wsl --install -d Ubuntu
```
Execute a distro instalada e faça suas devidas configurações.
Depois de configurar seu subsistema ubuntu, instale as seguintes bibliotecas:
```bash
sudo apt update
sudo apt upgrade
sudo apt install build-essential
sudo apt install gdb
sudo apt install libncurses5-dev
```
com isso seu subsistema esta preparado para compilar o programa.


## Compilando e executando o programa

Descompacte o arquivo numa pasta dentro do subsistema Linux.
É possivel navegar pelos arquivos presentes na instalação da distro usando o explorer do Windows executando o seguinte comando dentro do subssistema:
```bash
explorer.exe .
```

Depois de preparados os arquivos (*main.c* e *users.bin*) dentro de uma mesma pasta, para compilar o programa execute o seguinte comando:
```bash
gcc ./main.c -o WebLandsBank -lncurses -lm
```
E para executá-lo, execute;
```bash
./WebLandsBank
```

# Obrigado
![Menina de anime](https://media.tenor.com/-Yr3VTfHRZwAAAAd/arigato-ayigato.gif)