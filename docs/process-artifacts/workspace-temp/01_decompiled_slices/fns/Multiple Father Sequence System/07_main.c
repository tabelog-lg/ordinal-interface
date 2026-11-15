int __cdecl main(int _Argc,char **_Argv,char **_Env)

{
  undefined1 *puVar1;
  int *piVar2;
  char *pcVar3;
  undefined8 uVar4;
  ostream *poVar5;
  char *pcVar6;
  undefined8 in_R9;
  string local_4a8 [32];
  string local_488 [32];
  string local_468 [32];
  string local_448 [32];
  string local_428 [32];
  undefined1 local_408 [1016];
  
  __main();
  pcVar6 = "Ordinal Notation Protocol 2";
  puts("Ordinal Notation Protocol 2");
  name0(pcVar6,_Argv,_Env,in_R9);
  do {
    memset(local_408,0,1000);
    std::__cxx11::string::string(local_4a8);
    std::__cxx11::string::string(local_488);
    std::__cxx11::string::string(local_468);
    std::__cxx11::string::string(local_448);
    std::__cxx11::string::string(local_428);
    std::getline<>((istream *)&_ZSt3cin,local_4a8);
    puVar1 = (undefined1 *)std::__cxx11::string::operator[]((ulonglong)local_4a8);
    switch(*puVar1) {
    case 0x31:
      std::getline<>((istream *)&_ZSt3cin,local_488);
      pcVar6 = (char *)std::__cxx11::string::c_str();
      piVar2 = limit(pcVar6);
      arout(piVar2);
      break;
    case 0x32:
      std::getline<>((istream *)&_ZSt3cin,local_468);
      pcVar6 = (char *)std::__cxx11::string::c_str();
      uVar4 = type0(pcVar6);
      poVar5 = (ostream *)std::ostream::operator<<((ostream *)&_ZSt4cout,(int)uVar4);
      std::ostream::operator<<(poVar5,std::endl<>);
      break;
    case 0x33:
      std::getline<>((istream *)&_ZSt3cin,local_468);
      pcVar6 = (char *)std::__cxx11::string::c_str();
      piVar2 = precursor(pcVar6);
      arout(piVar2);
      break;
    case 0x34:
      std::getline<>((istream *)&_ZSt3cin,local_488);
      std::getline<>((istream *)&_ZSt3cin,local_468);
      pcVar6 = (char *)std::__cxx11::string::c_str();
      pcVar3 = (char *)std::__cxx11::string::c_str();
      piVar2 = expand(pcVar3,pcVar6);
      arout(piVar2);
      break;
    case 0x35:
      std::getline<>((istream *)&_ZSt3cin,local_468);
      std::getline<>((istream *)&_ZSt3cin,local_448);
      pcVar6 = (char *)std::__cxx11::string::c_str();
      pcVar3 = (char *)std::__cxx11::string::c_str();
      uVar4 = compare0(pcVar3,pcVar6);
      poVar5 = (ostream *)std::ostream::operator<<((ostream *)&_ZSt4cout,(int)uVar4);
      std::ostream::operator<<(poVar5,std::endl<>);
    }
    std::__cxx11::string::~string(local_428);
    std::__cxx11::string::~string(local_448);
    std::__cxx11::string::~string(local_468);
    std::__cxx11::string::~string(local_488);
    std::__cxx11::string::~string(local_4a8);
  } while( true );
}



// name0()
