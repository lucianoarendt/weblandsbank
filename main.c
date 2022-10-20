/* TRABALHO ALGII
*   Aluno: Luciano Henrique Arendt Rodrigues RA: 221022813
*   Aluno: Rafael Polonio RA: 221026941
*/
#include <ncurses.h>
#include <string.h>
#include <stdlib.h>
#include <stdarg.h>
#include <unistd.h>
#include <math.h>
#include <time.h>
#define BANKNAME "Web Lands Bank!"
int yMax, xMax;
const int cedulas[11] = {
    10000, 5000, 2000, 1000, 500, 200, 100, 50, 25, 10, 1
};
const char* months[12] = {
    "Janeiro", "Fevereiro", "Marco", "Abril", "Maio", "Junho", "Julho", "Agosto", "Setembro", "Outubro", "Novembro", "Dezembro"
};


typedef struct{
    char nome[50];
    char senha[50];
}Usuario;

char usuAreEqual(Usuario u, Usuario o){
    if(strcmp(u.nome, o.nome))
        return 0;
    
    if(strcmp(u.senha, o.senha))
        return 0;

    return 1;
}

typedef struct{
    Usuario* users;
    int size;
    int last;
}Usuarios;

Usuarios newUsuarios(){
    Usuarios ret;
    ret.size = 10;
    ret.last = -1;

    ret.users = (Usuario*)malloc(ret.size*sizeof(Usuario));

    return ret;
}

int usuAppend(Usuarios* users, Usuario u){
    if(strcmp(u.nome, "NULL")==0)return -1;

    if(++users->last==users->size){
        users->size *= 2;
        users->users = (Usuario*)realloc(users->users, users->size*sizeof(Usuario));
    }

    users->users[users->last] = u;

    return 0;
}

Usuario searchUsuByName(Usuarios *users, char *name){
    for(int i = 0; i<=users->last; i++){
        if(strcmp(users->users[i].nome, name) == 0){
            return users->users[i];
        }
    }

    Usuario u;
    strcpy(u.nome, "NULL");
    return u;
}

char temUsu(Usuarios *users, Usuario u){
    Usuario s = searchUsuByName(users, u.nome);
    if(strcmp(s.nome, "NULL") == 0) return 0;

    if(strcmp(s.senha, u.senha)) return 0;

    return 1;
}

int* saca(double valor){
    int *ret = (int*)malloc(11*sizeof(int));

    int v = (int)(valor*100);

    for(int i=0; i<11; i++){
        ret[i] = v/cedulas[i];
        v = v%cedulas[i];
    }

    return ret;
}

char* centenaParaExtenso(int c){ //recebe numeros de 1-999
    char numeros[3][20][13] ={
        {"Zero", "Um", "Dois", "Tres", "Quatro", "Cinco", "Seis", "Sete", "Oito", "Nove",
         "Dez", "Onze", "Doze", "Treze", "Quatorze", "Quinze", "Desesseis", "Desessete", "Desoito", "Desenove"},
        {"Vinte", "Trinta", "Quarenta", "Cinquenta", "Sessenta", "Setenta", "Oitenta",  "Noventa"},
        {"Cem", "Cento", "Duzentos", "Trezentos", "Quatrocentos", "Quinhentos", "Seiscentos", "Setecentos", "Oitocentos", "Novecentos"}
    };

    char *ret = (char*)malloc(35*sizeof(char));
    ret[0] = 0;
    
    int cent = c/100; c = c%100;
    int dez = c/10; 
    int uni = c%10;

    numeros[2][cent];

    if(cent){
        if(cent==1)
            strcat(ret, (dez || uni)?numeros[2][1]:numeros[2][0]);
        else 
            strcat(ret, numeros[2][cent]);

        if(dez || uni) strcat(ret, " e ");
    }
    if(dez){
        if(dez == 1)
            strcat(ret, numeros[0][10+uni]);
        else
            strcat(ret, numeros[1][dez-2]);      

        if(uni && dez!=1) strcat(ret, " e ");
    }
    if(uni && dez!=1){
       strcat(ret, numeros[0][uni]);
    }

    return ret;
}

char* intParaExtenso(long int n){
    if(n==0) return "Zero";

    char qual[5][2][10] = { 
        {"",""},{"Mil", "Mil"}, 
        {"Milhao", "Milhoes"}, 
        {"Bilhao", "Bilhoes"},
        {"Trilhao", "Trilhoes"}
    };

    char *ret = (char*)malloc(225*sizeof(char));
    ret[0]=0;

    long int v = n;
    for(int i = 4; i>=0; i--){
        long int potencia = (long int)pow(1000, i);
        int c = v/potencia;
        v %= potencia;

        if(c){
            strcat(ret, centenaParaExtenso(c));
            if(i!=0)strcat(ret, " ");
            strcat(ret, qual[i][c!=1]);
            if(potencia!=1&&v!=0) strcat(ret, ", ");
        }
    }

    return ret;
}

void limpaLinhasW(WINDOW *w, int l, ...){
    va_list vl;

    va_start(vl, l);
    for(int i = l; i>=0; i = va_arg(vl, int)){
        wmove(w, i,1); wclrtoeol(w);
    }
    va_end(vl);
    box(w, 0, 0);
}

int calcCenter(char *str, int xM){
    return (xM - strlen(str))/2;
}

int writeTitleW(WINDOW *w, char *str){
    int xM = getmaxx(w);
    mvwprintw(w, 1, calcCenter(str, xM), str);
}

char Login(Usuarios *users){
    Usuario u;

    curs_set(1); echo();
    WINDOW *win = newwin(yMax/2, xMax/2, yMax/4, xMax/4);
    box(win, 0, 0);

    int ym, xm;
    getmaxyx(win, ym, xm);

    writeTitleW(win, BANKNAME);
    mvwprintw(win, 3, 2, "Usuario: ");
    mvwprintw(win, 6, 2, "Senha: ");

    char sucesso = 0; int tentativas = 0;
    while(!sucesso && tentativas<3){
        limpaLinhasW(win, 4, 7); //limpa as linhas de entrada do login

        mvwscanw(win, 4, 4, "%s", u.nome);
        mvwscanw(win, 7, 4, "%s", u.senha);

        sucesso = temUsu(users, u);

        tentativas++;
        limpaLinhasW(win, ym-2); //limpa a linha de mensagem
        mvwprintw(win, ym-2, 2, "%s", (sucesso)?"Logado com sucesso!": (tentativas<3?"Usuario ou senha incorretos!":"Excedido o numero de tentativas!"));
        mvwprintw(win, ym-2, xm-15, "Tentativas: %d", 3-tentativas);
        
    }

    curs_set(0); wrefresh(win);
    sleep(1);
    wclear(win); wrefresh(win);

    return tentativas<3;
}

void animacaoImprimindo(WINDOW *win){
    char *animacoes[3] = {
        ".  ", " . ", "  ."
    };
    for(int i=0; i<6; i++){
        mvwprintw(win,
                yMax-2, calcCenter("Imprimindo (   )!", win->_maxx),
                "Imprimindo (%s)!", animacoes[i%3]
        );
        wrefresh(win);
        sleep(1);
    }
    mvwprintw(win,
            yMax-2, calcCenter("    Impresso!    ", win->_maxx),
            "    Impresso!    "
    );
    wrefresh(win);
}

void Banco(){
    curs_set(0); noecho();

    WINDOW *menu = newwin(yMax/2, xMax/3, yMax/4, 0);
    box(menu, 0, 0);
    int ym = getmaxy(menu); 
    keypad(menu, true);

    writeTitleW(menu, BANKNAME);

    WINDOW *win = newwin(yMax, (xMax*2)/3, 0, xMax/3);
    int xw = getmaxx(win); 
    box(win, 0, 0);
    writeTitleW(win, "Bem Vindo ao Nosso Banco!");
    wrefresh(win);

    WINDOW *cheque = newwin(7, xw-6, yMax-11, xMax/3 + 3);

    char* choices[3]={
        "Sacar Valor!",
        "Preencher Cheque!",
        "Log out!"
    };
    int key=0, highlight=0;
    do{
    while(key != 10 /*ENTER*/){
        //Writes the menu
        for(int i = 0;i<3;i++){
            if(i == highlight) wattron(menu, A_REVERSE);
            mvwprintw(menu, i+3, 2, "%s", choices[i]);
            wattroff(menu, A_REVERSE);
        }

        wrefresh(cheque);
        key = wgetch(menu);

        switch (key){
            case KEY_UP: //if key is up, rise the highlight
                highlight--;
                if(highlight == -1) highlight = 2; //if surpasses the upper limit, puts the highlight in the last position
                break;
            
            case KEY_DOWN: //if key is down, lower the highlight
                highlight++;
                if(highlight==3) highlight = 0; //if surpasses the down limit, puts the highlight in the first position
                break;
        }
    }

    wmove(win, 3, 1); wclrtobot(win); box(win, 0, 0);
    mvwprintw(win, 3, 2, "Sua escolha foi: %s", choices[highlight]);
    
    if(highlight == 0){
        mvwprintw(win,5, 2, "Digite o valor a ser sacado: ");
        double valor = 0;
        curs_set(1); echo();
        wscanw(win, "%lf", &valor);
        curs_set(0); noecho();

        int *saque = saca(valor);

        mvwprintw(win, 7, 2, "Dinheiro a ser sacado:");
        for(int i=0; i<11; i++){
            mvwprintw(win, i+8, 4, "%d x B$%.2f", saque[i], cedulas[i]/100.0);
        }
        animacaoImprimindo(win);
    }else if(highlight == 1){
        mvwprintw(win,5, 2, "Digite o valor desejado no cheque: ");
        double valor = 0;
        curs_set(1); echo();
        wscanw(win, "%lf", &valor);
        curs_set(0); noecho();

        long int inteiro = (long int)(valor*100);
        long int bits = inteiro/100;
        int centBits = (int)(inteiro - bits*100);

        time_t t = time(NULL);
        struct tm tm = *localtime(&t);

        mvwprintw(cheque, 0, 0, "Cheque do WebLandsBanks:");
        mvwprintw(cheque, 0, xw-28,  "%d de %s de %d.", tm.tm_mday, months[tm.tm_mon], tm.tm_year + 1900);
        mvwprintw(cheque, 2, 2, "B$%.2lf", valor);
        mvwprintw(cheque, 3, 2, "%s Bit%s", intParaExtenso(bits), bits==1?"":"s");
        if(centBits)wprintw(cheque, " e %s CentBit%s", centenaParaExtenso(centBits), centBits==1?"":"s");
        
        wrefresh(cheque);
        animacaoImprimindo(win);
        wprintw(cheque, "");
        wrefresh(cheque);
    }
   
    key = 0;
    }while(highlight!=2);

    
    wclear(win); wrefresh(win);
    wclear(menu); wrefresh(menu);
    wclear(cheque); wrefresh(cheque);
}

void registrarUsu(Usuario u, Usuarios* users){
    FILE *f;
    f = fopen("users.bin", "ab");

    usuAppend(users, u);
    fwrite(&u, sizeof(Usuario),  1, f);

    fclose(f);
}

void lerUsuarios(Usuarios *users){  
    FILE *f;
    f = fopen("users.bin", "rb");
    
    Usuario u;
    while(fread(&u, sizeof(Usuario), 1, f)>0){
        usuAppend(users, u);
    }
    
    fclose(f);
}

void Registrar(Usuarios *users){
    Usuario u;

    curs_set(1); echo();
    WINDOW *win = newwin(yMax/2, xMax/2, yMax/4, xMax/4);
    box(win, 0, 0);

    int ym, xm;
    getmaxyx(win, ym, xm);

    writeTitleW(win, BANKNAME);
    mvwprintw(win, 3, 2, "Usuario: ");
    mvwprintw(win, 6, 2, "Senha: ");

    char sucesso = 0; int tentativas = 0;
    while(!sucesso && tentativas<3){
        limpaLinhasW(win, 4, 7); //limpa as linhas de entrada do login

        mvwscanw(win, 4, 4, "%s", u.nome);
        mvwscanw(win, 7, 4, "%s", u.senha);

        Usuario s = searchUsuByName(users, u.nome);
        sucesso = strcmp(s.nome, "NULL")==0;
        if(sucesso) {
            registrarUsu(u, users);
        }
        tentativas++;
        wmove(win, ym-2, 1); wclrtoeol(win); box(win, 0,0);        
        mvwprintw(win, ym-2, 2, "%s", (sucesso)?"Registrado com sucesso!": (tentativas<3?"Usuario já existente!":"Excedido o numero de tentativas!"));
        mvwprintw(win, ym-2, xm-15, "Tentativas: %d", 3-tentativas);
    }

    curs_set(0); wrefresh(win);
    sleep(1);
    wclear(win); wrefresh(win);
}

void MenuPrincipal(Usuarios *users){
    curs_set(0); noecho();
    WINDOW *win = newwin(yMax/3, xMax/3, yMax/2-yMax/6, xMax/2-xMax/6);
    keypad(win, true);

    char* choices[3]={
        "Logar!",
        "Registrar!",
        "Sair!"
    };

    int key=0, highlight=0;
    do{
    box(win, 0, 0);
    writeTitleW(win, BANKNAME);
    while(key != 10 /*ENTER*/){
        //Writes the menu
        for(int i = 0;i<3;i++){
            if(i == highlight) wattron(win, A_REVERSE);
            mvwprintw(win, i+3, 2, "%s", choices[i]);
            wattroff(win, A_REVERSE);
        }

        key = wgetch(win);

        switch (key){
            case KEY_UP: //if key is up, rise the highlight
                highlight--;
                if(highlight == -1) highlight = 2; //if surpasses the upper limit, puts the highlight in the last position
                break;
            
            case KEY_DOWN: //if key is down, lower the highlight
                highlight++;
                if(highlight==3) highlight = 0; //if surpasses the down limit, puts the highlight in the first position
                break;
        }
    }

    if(highlight==0){
        char logou = Login(users);
        if(logou) Banco();
    }
    else if(highlight==1){
        Registrar(users);
    }

    key=0;
    }while(highlight!=2);
}

int main(){	
    initscr();
    getmaxyx(stdscr, yMax, xMax);

    Usuarios users = newUsuarios();
    lerUsuarios(&users);

    MenuPrincipal(&users);
            
    endwin();			
    return 0;
}