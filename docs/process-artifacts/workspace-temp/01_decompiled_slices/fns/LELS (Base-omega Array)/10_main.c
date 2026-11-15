int __cdecl main(int _Argc,char **_Argv,char **_Env)

{
  undefined1 *puVar1;
  char *pcVar2;
  char *pcVar3;
  string local_27c8 [32];
  string local_27a8 [32];
  string local_2788 [32];
  string local_2768 [32];
  string local_2748 [32];
  undefined1 local_2728 [10000];
  undefined8 uStack_18;
  
  uStack_18 = 0x4021f7;
  __main();
  puts("Ordinal Notation Protocol 2");
  name0();
  do {
    x = 0;
    y = 0;
    memset(local_2728,0,10000);
    std::__cxx11::string::string(local_27c8);
    std::__cxx11::string::string(local_27a8);
    std::__cxx11::string::string(local_2788);
    std::__cxx11::string::string(local_2768);
    std::__cxx11::string::string(local_2748);
    std::getline<>((istream *)&_ZSt3cin,local_27c8);
    puVar1 = (undefined1 *)std::__cxx11::string::operator[]((ulonglong)local_27c8);
    switch(*puVar1) {
    case 0x31:
      std::getline<>((istream *)&_ZSt3cin,local_27a8);
      pcVar2 = (char *)std::__cxx11::string::c_str();
      limit(pcVar2);
      break;
    case 0x32:
      std::getline<>((istream *)&_ZSt3cin,local_2788);
      pcVar2 = (char *)std::__cxx11::string::c_str();
      type0(pcVar2);
      break;
    case 0x33:
      std::getline<>((istream *)&_ZSt3cin,local_2788);
      pcVar2 = (char *)std::__cxx11::string::c_str();
      precursor(pcVar2);
      break;
    case 0x34:
      std::getline<>((istream *)&_ZSt3cin,local_27a8);
      std::getline<>((istream *)&_ZSt3cin,local_2788);
      pcVar2 = (char *)std::__cxx11::string::c_str();
      pcVar3 = (char *)std::__cxx11::string::c_str();
      expand(pcVar3,pcVar2);
      break;
    case 0x35:
      std::getline<>((istream *)&_ZSt3cin,local_2788);
      std::getline<>((istream *)&_ZSt3cin,local_2768);
      pcVar2 = (char *)std::__cxx11::string::c_str();
      pcVar3 = (char *)std::__cxx11::string::c_str();
      compare0(pcVar3,pcVar2);
    }
    std::__cxx11::string::~string(local_2748);
    std::__cxx11::string::~string(local_2768);
    std::__cxx11::string::~string(local_2788);
    std::__cxx11::string::~string(local_27a8);
    std::__cxx11::string::~string(local_27c8);
  } while( true );
}



// name0()
