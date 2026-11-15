#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define U 10
#define W 10000
#include <math.h>
#define V 300
#define L 20

using namespace std;
int fn[V],x=0,y=0;;

void arout(int a[],int x)//输出数组
{
    int i;
    cout<<'(';
for(i=0;i<x;i++)
    {
    if(i!=x-1) cout<<a[i]<<',';
    else cout<<a[i]<<')';
    }
}
int *txar(char s[40])//转字符串为数组
{
    int l,i,j,ap[L]={0},*pap;
    l=strlen(s);
    for(i=0,j=0;j<l;i++)
        {ap[i]=atoi(s+j);j+=(int)log10(ap[i]*100+1);}
    pap=ap;
return(pap);
}
int **txma(char s[W])//转字符串为矩阵
{
    int i,j,**pm,*p[V],x0=0,y0=0,o[V][L]={0},*pi;
    char s2[W],*po,sr[40]={'\0'};
    strcpy(s2,s);
    for(i=0;i<V;i++)
        {
        for(po=strstr(s2,"(")+1,j=0;po<strstr(s2,")");po++,j++)
            sr[j]=*po;
        for(pi=txar(sr),j=0;j<L;pi++,j++)
            o[i][j]=*pi;
        p[i]=o[i];
        if(x==1) y=strlen(sr)/2+1;
        x++;
        for(j=0;j<40;j++) sr[j]='\0';
        *strstr(s2,"(")=',';
        if(*(strstr(s2,")")+1)=='\0') break;
        *strstr(s2,")")=',';
        }
    for(i=0;i<V;i++)
        p[i]=o[i];
    pm=p;
return(pm);
}
void maout(int **a,int x,int y)//输出矩阵
{
    int i;
    for(i=0;i<x;i++)
        arout(*(a+i),y);
        cout<<endl;
}
int comp(int aa[],int bb[])
{
    int i;
    for(i=0;i<V;i++)
        if(aa[i]!=bb[i]) break;
    if(aa[i]<bb[i]) return(-1);
    else if (aa[i]>bb[i]) return 1;
    else return 0;
}
int max2(int i1,int i2)
{
    if(i1<i2) return(i2);
    else return(i1);
}


void limit(char n[U])/*输出序数的极限基本列*/
{
    int c[V][L]={0},**fc,*fcp[V],i;
    for(i=0;i<atoi(n);i++)
        c[1][i]=1;
    for(i=0;i<V;i++)
        fcp[i]=c[i];
    fc=fcp;//
    if(atoi(n)==0) {cout<<"(0)(0)"<<endl;}else
     maout(fc,2,atoi(n));
}
void type0(char a[W])/*判断序数的性质*/
{
    if(strlen(a)<3) cout<<'1'<<endl;
    else{
    int **c,i,fl=1;
    c=txma(a);
    for(i=0;i<y;i++)
        if(*(*(c+x-1)+i)!=0) fl=0;
    if(fl==1) cout<<'2'<<endl;
        else cout<<'3'<<endl;
}}
void precursor(char a[W])/*输出前驱*/
{
    int **c,i;
    c=txma(a);
    if(x==1) cout<<'0'<<endl;
    else maout(c,x-1,y);
}
void expand(char n[U],char a[W])/*输出极限序数的展开*/
{
    int **c,(*cc)[L],i,j,m,t;
    int* Ex(int a[V][L],int n);
    m=atoi(n);
    c=txma(a);
    for(i=0;i<x;i++)
        for(j=0;j<y;j++) *(*(cc+i)+j)=*(*(c+i)+j);
    if(m==0) maout(c,x-1,y);
    else {
          Ex(cc,m);
          for(i=0;i<x;i++)
            {
            cout<<'(';
            for(j=0;j<y;j++)
                {
                if(j==y-1) cout<<*(*(cc+i)+j)<<')';
                else cout<<*(*(cc+i)+j)<<',';
                }
            }
          cout<<endl;
          }
}
void compare0(char a[W],char b[W])/*序数大小比较*/
{
    if(strlen(b)<3) cout<<'1'<<endl;
        else if(strlen(a)<3) cout<<'2'<<endl;
        else{
    int **c,*d,i,j,x2[V][L]={0},xp,zp;
    c=txma(a);
    for(i=0;i<V;i++)
        for(j=0;j<L;j++)
            x2[i][j]=*(*(c+i)+j);
    xp=x;
    x=0;
    c=txma(b);
    for(i=0,d=x2[0];comp(*(c+i),d)==0&&i<max2(x,xp);i++,d=x2[i]);
    zp=comp(*(c+i),d);//printf("%d___",zp);
    if(zp==-1||(zp==0&&xp>=x)) cout<<'1'<<endl;
    else cout<<'2'<<endl;
}
}

int main()
{
puts("Ordinal Notation Protocol 2");;
void name0();name0();
do{
//char a0[1]={'\0'},n[U]={'\0'},a[W]={'\0'},b[W]={'\0'};
x=0;y=0;
char c[W]={'\0'};
string ss,n,a,b,cs;
getline(cin,ss);
    switch(ss[0])
        {
        case '1' :{getline(cin,n);limit((char*)n.c_str());} break;
        case '2' :{getline(cin,a);type0((char*)a.c_str());} break;
        case '3' :{getline(cin,a);precursor((char*)a.c_str());} break;
        case '4' :{getline(cin,n);getline(cin,a);expand((char*)n.c_str(),(char*)a.c_str());} break;
        case '5' :{getline(cin,a);getline(cin,b);compare0((char*)a.c_str(),(char*)b.c_str());}
        }

}while(1);
return 0;
}

void name0()
{
puts("Parented Bashicu Matrix");
}



int ac[V][L]={0};
void Ex(int a[V][L],int n)
{//printf("!!!!%d,%d!!!!",p,b-ud);
/*序列为a、项数为x、基本列序号为n*/
int t,i,j,de[L]={0},r,l;//t是行级
for(i=0;i<x;i++)
    for(j=0;j<y;j++) {ac[i][j]=a[i][j];}
for(t=0;a[x-1][t]!=0;t++);t-=1;
r=a[x-1][t]-1;
l=x-1-r;
if(x==2&&y!=1) y-=1;
for(j=t;j<y;j++) a[x-1][j]=a[r][j];
for(i=x;i<x+n*l+1;i++)
    {
    if((i-r)/l*l==i-r) for(j=0;j<y;j++) j<t?a[i][j]=a[i-l][j]+l:a[i][j]=a[i-l][j];
    else for(j=0;j<y;j++) a[i-l][j]>=a[x-1][t]?a[i][j]=a[i-l][j]+l:a[i][j]=a[i-l][j];
    }
x=x+n*l-1;
}


