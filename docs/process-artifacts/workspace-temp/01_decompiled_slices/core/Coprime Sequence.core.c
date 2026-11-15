void arout(int *param_1)

{
  ostream *poVar1;
  int local_c;
  
  if (*param_1 == 0) {
    poVar1 = std::operator<<((ostream *)&_ZSt4cout,'0');
    std::ostream::operator<<(poVar1,std::endl<>);
  }
  else {
    for (local_c = 0; param_1[local_c] != 0; local_c = local_c + 1) {
      if (param_1[(longlong)local_c + 1] == 0) {
        poVar1 = (ostream *)std::ostream::operator<<((ostream *)&_ZSt4cout,param_1[local_c]);
        std::ostream::operator<<(poVar1,std::endl<>);
      }
      else {
        poVar1 = (ostream *)std::ostream::operator<<((ostream *)&_ZSt4cout,param_1[local_c]);
        std::operator<<(poVar1,',');
      }
    }
  }
  return;
}



// txar(char*)

int * txar(char *param_1)

{
  int iVar1;
  size_t sVar2;
  double dVar3;
  int local_7e8 [501];
  int local_14;
  int local_10;
  int local_c;
  
  memset(local_7e8,0,2000);
  sVar2 = strlen(param_1);
  local_14 = (int)sVar2;
  local_c = 0;
  for (local_10 = 0; local_10 < local_14; local_10 = local_10 + (int)dVar3) {
    iVar1 = atoi(param_1 + local_10);
    local_7e8[local_c] = iVar1;
    dVar3 = std::log10<int>(local_7e8[local_c] * 100 + 1);
    local_c = local_c + 1;
  }
  return local_7e8;
}



// limit(char*)

undefined4 * limit(char *param_1)

{
  undefined1 local_bc8 [1008];
  undefined4 local_7d8 [500];
  
  memset(local_7d8,0,2000);
  memset(local_bc8,0,1000);
  local_7d8[0] = 1;
  atoi(param_1);
  return local_7d8;
}



// type0(char*)

undefined8 type0(char *param_1)

{
  int *piVar1;
  undefined8 uVar2;
  int local_c;
  
  piVar1 = txar(param_1);
  for (local_c = 0; piVar1[local_c] != 0; local_c = local_c + 1) {
  }
  if (*piVar1 == 0) {
    uVar2 = 1;
  }
  else if (piVar1[(longlong)local_c + -1] == 1) {
    uVar2 = 2;
  }
  else {
    uVar2 = 3;
  }
  return uVar2;
}



// precursor(char*)

int * precursor(char *param_1)

{
  int *piVar1;
  int local_c;
  
  piVar1 = txar(param_1);
  for (local_c = 1; piVar1[local_c] != 0; local_c = local_c + 1) {
  }
  piVar1[(longlong)local_c + -1] = 0;
  if (x == 1) {
    piVar1 = (int *)&s0;
  }
  return piVar1;
}



// expand(char*, char*)

int * expand(char *param_1,char *param_2)

{
  int iVar1;
  int *piVar2;
  int local_c;
  
  iVar1 = atoi(param_1);
  piVar2 = txar(param_2);
  for (local_c = 1; piVar2[local_c] != 0; local_c = local_c + 1) {
  }
  x = local_c;
  if (iVar1 == 0) {
    piVar2[(longlong)local_c + -1] = 0;
  }
  else {
    Ex((longlong)piVar2,iVar1);
  }
  return piVar2;
}



// compare0(char*, char*)

undefined8 compare0(char *param_1,char *param_2)

{
  undefined8 uVar1;
  int local_7f8 [502];
  int *local_20;
  int *local_18;
  int local_c;
  
  memset(local_7f8,0,2000);
  local_18 = txar(param_1);
  for (local_c = 0; local_18[local_c] != 0; local_c = local_c + 1) {
    local_7f8[local_c] = local_18[local_c];
  }
  local_20 = txar(param_2);
  for (local_c = 0; local_7f8[local_c] == local_20[local_c]; local_c = local_c + 1) {
  }
  if (local_7f8[local_c] < local_20[local_c]) {
    uVar1 = 2;
  }
  else {
    uVar1 = 1;
  }
  return uVar1;
}



int __cdecl main(int _Argc,char **_Argv,char **_Env)

{
  undefined1 *puVar1;
  int *piVar2;
  char *pcVar3;
  char *pcVar4;
  undefined8 uVar5;
  ostream *poVar6;
  string local_4a8 [32];
  string local_488 [32];
  string local_468 [32];
  string local_448 [32];
  string local_428 [32];
  undefined1 local_408 [1016];
  
  __main();
  puts("Ordinal Notation Protocol 2");
  name0();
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
      pcVar3 = (char *)std::__cxx11::string::c_str();
      piVar2 = limit(pcVar3);
      arout(piVar2);
      break;
    case 0x32:
      std::getline<>((istream *)&_ZSt3cin,local_468);
      pcVar3 = (char *)std::__cxx11::string::c_str();
      uVar5 = type0(pcVar3);
      poVar6 = (ostream *)std::ostream::operator<<((ostream *)&_ZSt4cout,(int)uVar5);
      std::ostream::operator<<(poVar6,std::endl<>);
      break;
    case 0x33:
      std::getline<>((istream *)&_ZSt3cin,local_468);
      pcVar3 = (char *)std::__cxx11::string::c_str();
      piVar2 = precursor(pcVar3);
      arout(piVar2);
      break;
    case 0x34:
      std::getline<>((istream *)&_ZSt3cin,local_488);
      std::getline<>((istream *)&_ZSt3cin,local_468);
      pcVar3 = (char *)std::__cxx11::string::c_str();
      pcVar4 = (char *)std::__cxx11::string::c_str();
      piVar2 = expand(pcVar4,pcVar3);
      arout(piVar2);
      break;
    case 0x35:
      std::getline<>((istream *)&_ZSt3cin,local_468);
      std::getline<>((istream *)&_ZSt3cin,local_448);
      pcVar3 = (char *)std::__cxx11::string::c_str();
      pcVar4 = (char *)std::__cxx11::string::c_str();
      uVar5 = compare0(pcVar4,pcVar3);
      poVar6 = (ostream *)std::ostream::operator<<((ostream *)&_ZSt4cout,(int)uVar5);
      std::ostream::operator<<(poVar6,std::endl<>);
    }
    std::__cxx11::string::~string(local_428);
    std::__cxx11::string::~string(local_448);
    std::__cxx11::string::~string(local_468);
    std::__cxx11::string::~string(local_488);
    std::__cxx11::string::~string(local_4a8);
  } while( true );
}



// name0()

void name0(void)

{
  puts("Coprime Series sequence");
  return;
}



// coprime(int, int)

undefined8 coprime(int param_1,int param_2)

{
  int local_c;
  
  local_c = 2;
  while( true ) {
    if (param_1 + 1 < local_c) {
      return 0;
    }
    if ((param_1 == (param_1 / local_c) * local_c) && (param_2 == (param_2 / local_c) * local_c))
    break;
    local_c = local_c + 1;
  }
  return 1;
}



// WARNING: Function: ___chkstk_ms replaced with injection: alloca_probe
// Ex(int*, int)

void Ex(longlong param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined8 uVar4;
  int local_fb8 [1001];
  int local_14;
  undefined8 local_10;
  
  local_10 = 0x401da9;
  memset(local_fb8,0,2000);
  local_fb8[0] = 0;
  local_10 = CONCAT44(local_10._4_4_,1);
  do {
    if (x <= (int)local_10) {
      local_10._4_4_ = local_fb8[x + -1];
      while( true ) {
        uVar4 = coprime(*(int *)(param_1 + (longlong)x * 4 + -4),
                        *(int *)(param_1 + (longlong)local_10._4_4_ * 4));
        if ((int)uVar4 != 1) break;
        local_10._4_4_ = local_fb8[local_10._4_4_];
      }
      l = (x + -1) - local_10._4_4_;
      iVar1 = *(int *)(param_1 + (longlong)x * 4 + -4);
      iVar2 = *(int *)(param_1 + (longlong)local_10._4_4_ * 4);
      for (iVar3 = x + -1; iVar3 < l * param_2 + x + -1; iVar3 = iVar3 + 1) {
        *(int *)(param_1 + (longlong)iVar3 * 4) =
             (iVar1 - iVar2) + -1 + *(int *)(param_1 + (longlong)(iVar3 - l) * 4);
      }
      return;
    }
    if (*(int *)(param_1 + (longlong)(int)local_10 * 4) == 1) {
      local_fb8[(int)local_10] = -1;
    }
    else {
      for (local_14 = (int)local_10; -1 < local_14; local_14 = local_14 + -1) {
        if (*(int *)(param_1 + (longlong)local_14 * 4) <
            *(int *)(param_1 + (longlong)(int)local_10 * 4)) {
          local_fb8[(int)local_10] = local_14;
          break;
        }
      }
    }
    local_10 = CONCAT44(local_10._4_4_,(int)local_10 + 1);
  } while( true );
}


