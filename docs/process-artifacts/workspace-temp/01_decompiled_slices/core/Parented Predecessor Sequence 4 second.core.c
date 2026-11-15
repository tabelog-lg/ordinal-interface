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
        poVar1 = (ostream *)std::ostream::operator<<((ostream *)&_ZSt4cout,param_1[local_c] + -1);
        std::ostream::operator<<(poVar1,std::endl<>);
      }
      else {
        poVar1 = (ostream *)std::ostream::operator<<((ostream *)&_ZSt4cout,param_1[local_c] + -1);
        std::operator<<(poVar1,',');
      }
    }
  }
  return;
}



// txar(char*)

int * txar(char *param_1)

{
  bool bVar1;
  int iVar2;
  size_t sVar3;
  undefined7 extraout_var;
  double dVar4;
  int local_7f8 [501];
  int local_24;
  int local_20;
  int local_1c;
  
  memset(local_7f8,0,2000);
  sVar3 = strlen(param_1);
  local_24 = (int)sVar3;
  local_1c = 0;
  local_20 = 0;
  while (local_20 < local_24) {
    iVar2 = atoi(param_1 + local_20);
    local_7f8[local_1c] = iVar2;
    iVar2 = local_7f8[local_1c];
    bVar1 = flzero(local_7f8[local_1c]);
    dVar4 = std::log10<int>(((int)CONCAT71(extraout_var,bVar1) + iVar2) * 100 + 1);
    local_20 = local_20 + (int)dVar4;
    local_7f8[local_1c] = local_7f8[local_1c] + 1;
    local_1c = local_1c + 1;
  }
  return local_7f8;
}



// limit(char*)

int * limit(char *param_1)

{
  int iVar1;
  undefined1 local_bd8 [1008];
  int local_7e8 [503];
  int local_c;
  
  memset(local_7e8,0,2000);
  memset(local_bd8,0,1000);
  local_c = 0;
  while( true ) {
    iVar1 = atoi(param_1);
    if (iVar1 < local_c) break;
    local_7e8[local_c] = local_c + 1;
    local_c = local_c + 1;
  }
  return local_7e8;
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
  puts("second extremely weak Parented Predecessor Sequence 4");
  return;
}



// precpr(int*, int*, int)

undefined8 precpr(longlong param_1,longlong param_2,int param_3)

{
  int local_c;
  
  local_c = 0;
  while( true ) {
    if (param_3 < local_c) {
      return 0;
    }
    if (*(int *)(param_1 + (longlong)local_c * 4) < *(int *)(param_2 + (longlong)local_c * 4))
    break;
    if (*(int *)(param_2 + (longlong)local_c * 4) < *(int *)(param_1 + (longlong)local_c * 4)) {
      return 1;
    }
    local_c = local_c + 1;
  }
  return 2;
}



// Ex(int*, int)

void Ex(longlong param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  
  iVar1 = *(int *)(param_1 + (longlong)x * 4 + -4);
  iVar2 = iVar1 + -2;
  iVar3 = (x + -1) - iVar2;
  for (local_10 = x + -2; iVar2 < local_10; local_10 = local_10 + -1) {
    if (*(int *)(param_1 + (longlong)local_10 * 4) == *(int *)(param_1 + (longlong)iVar2 * 4)) {
      *(undefined4 *)(param_1 + (longlong)x * 4 + -4) =
           *(undefined4 *)((longlong)iVar2 * 4 + param_1);
    }
  }
  if (*(int *)(param_1 + (longlong)x * 4 + -4) != *(int *)(param_1 + (longlong)iVar2 * 4)) {
    for (local_c = *(int *)(param_1 + (longlong)x * 4 + -4) + -3;
        *(int *)(param_1 + (longlong)iVar2 * 4) + -1 <= local_c; local_c = local_c + -1) {
      if (*(int *)(param_1 + (longlong)local_c * 4) == *(int *)(param_1 + (longlong)iVar2 * 4)) {
        *(int *)(param_1 + (longlong)x * 4 + -4) = local_c + 2;
        break;
      }
      if (*(int *)(param_1 + (longlong)local_c * 4) < *(int *)(param_1 + (longlong)iVar2 * 4)) {
        local_c = *(int *)(param_1 + (longlong)iVar2 * 4) + -1;
      }
      if (local_c == *(int *)(param_1 + (longlong)iVar2 * 4) + -1) {
        *(undefined4 *)(param_1 + (longlong)x * 4 + -4) =
             *(undefined4 *)((longlong)iVar2 * 4 + param_1);
      }
    }
  }
  for (local_c = 0; local_c < param_2; local_c = local_c + 1) {
    for (local_14 = 0; local_14 < iVar3; local_14 = local_14 + 1) {
      if ((((local_14 + x + -1 + local_c * iVar3) - iVar2) / iVar3) * iVar3 ==
          (local_14 + x + -1 + local_c * iVar3) - iVar2) {
        if (*(int *)(param_1 + (longlong)x * 4 + -4) == *(int *)(param_1 + (longlong)iVar2 * 4)) {
          *(undefined4 *)(param_1 + (longlong)(local_14 + x + -1 + (local_c + 1) * iVar3) * 4) =
               *(undefined4 *)((longlong)(local_14 + x + -1 + local_c * iVar3) * 4 + param_1);
        }
        else {
          *(int *)(param_1 + (longlong)(local_14 + x + -1 + (local_c + 1) * iVar3) * 4) =
               iVar3 + *(int *)(param_1 + (longlong)(local_14 + x + -1 + local_c * iVar3) * 4);
        }
      }
      else if (iVar1 + -1 <
               *(int *)(param_1 + (longlong)(local_14 + x + -1 + (local_c + -1) * iVar3) * 4)) {
        *(int *)(param_1 + (longlong)(local_14 + x + -1 + local_c * iVar3) * 4) =
             iVar3 + *(int *)(param_1 + (longlong)(local_14 + x + -1 + (local_c + -1) * iVar3) * 4);
      }
      else {
        *(undefined4 *)(param_1 + (longlong)(local_14 + x + -1 + local_c * iVar3) * 4) =
             *(undefined4 *)((longlong)(local_14 + x + -1 + (local_c + -1) * iVar3) * 4 + param_1);
      }
    }
  }
  *(undefined4 *)(param_1 + (longlong)(param_2 * iVar3 + x + -1) * 4) = 0;
  return;
}


