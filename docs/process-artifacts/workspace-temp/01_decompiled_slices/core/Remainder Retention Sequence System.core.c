void arout(longlong param_1)

{
  ostream *poVar1;
  int local_c;
  
  if (*(int *)(param_1 + 4) == 0) {
    poVar1 = std::operator<<((ostream *)&_ZSt4cout,'0');
    std::ostream::operator<<(poVar1,std::endl<>);
  }
  else {
    local_c = 1;
    while (*(int *)(param_1 + (longlong)local_c * 4) != 0) {
      if (*(int *)(param_1 + ((longlong)local_c + 1) * 4) == 0) {
        poVar1 = (ostream *)
                 std::ostream::operator<<
                           ((ostream *)&_ZSt4cout,*(int *)(param_1 + (longlong)local_c * 4));
        std::ostream::operator<<(poVar1,std::endl<>);
      }
      else {
        poVar1 = (ostream *)
                 std::ostream::operator<<
                           ((ostream *)&_ZSt4cout,*(int *)(param_1 + (longlong)local_c * 4));
        std::operator<<(poVar1,' ');
      }
      local_c = local_c + 1;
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
  local_c = 1;
  for (local_10 = 0; local_10 < local_14; local_10 = local_10 + (int)dVar3) {
    iVar1 = atoi(param_1 + local_10);
    local_7e8[local_c] = iVar1;
    dVar3 = std::log10<int>(local_7e8[local_c] * 100 + 1);
    local_c = local_c + 1;
  }
  return local_7e8;
}



// limit(char*)

undefined1 * limit(char *param_1)

{
  undefined1 local_bc8 [1008];
  undefined1 local_7d8 [4];
  undefined4 local_7d4;
  
  memset(local_7d8,0,2000);
  memset(local_bc8,0,1000);
  local_7d4 = 1;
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
  for (local_c = 1; piVar1[local_c] != 0; local_c = local_c + 1) {
  }
  if (piVar1[1] == 0) {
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
  for (local_c = 1; local_18[local_c] != 0; local_c = local_c + 1) {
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
      puVar1 = limit(pcVar3);
      arout((longlong)puVar1);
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
      arout((longlong)piVar2);
      break;
    case 0x34:
      std::getline<>((istream *)&_ZSt3cin,local_488);
      std::getline<>((istream *)&_ZSt3cin,local_468);
      pcVar3 = (char *)std::__cxx11::string::c_str();
      pcVar4 = (char *)std::__cxx11::string::c_str();
      piVar2 = expand(pcVar4,pcVar3);
      arout((longlong)piVar2);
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
  puts("Remainder Retention Sequence System");
  return;
}



// WARNING: Function: ___chkstk_ms replaced with injection: alloca_probe
// Ex(int*, int)

void Ex(longlong param_1,int param_2)

{
  uint uVar1;
  int *piVar2;
  pair<int,int> local_1f88 [4];
  int iStack_1f84;
  pair<int,int> local_1f80 [3992];
  int local_fe8 [1000];
  undefined8 local_48;
  undefined4 local_40;
  undefined4 local_3c;
  undefined8 local_38;
  int local_30;
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  undefined8 local_10;
  
  local_10 = 0x401d56;
  memset(local_fe8,0,2000);
  memset(local_1f88,0,4000);
  x = x + -1;
  piVar2 = (int *)(param_1 + (longlong)x * 4);
  *piVar2 = *piVar2 + -1;
  local_40 = 0;
  local_3c = 1;
  local_48 = std::make_pair<int,int>(&local_3c,&local_40);
  std::pair<int,int>::operator=(local_1f80,(longlong)&local_48);
  for (local_14 = 2; local_14 <= x; local_14 = local_14 + 1) {
    for (local_18 = 1; local_18 < local_14; local_18 = local_18 + 1) {
      if (*(int *)(param_1 + (longlong)local_18 * 4) <= *(int *)(param_1 + (longlong)local_14 * 4))
      {
        local_fe8[local_14] = local_18;
        local_30 = *(int *)(param_1 + (longlong)local_14 * 4) %
                   *(int *)(param_1 + (longlong)local_18 * 4);
        local_2c = *(int *)(param_1 + (longlong)local_14 * 4) /
                   *(int *)(param_1 + (longlong)local_18 * 4);
        local_38 = std::make_pair<int,int>(&local_2c,&local_30);
        std::pair<int,int>::operator=(local_1f88 + (longlong)local_14 * 8,(longlong)&local_38);
      }
    }
  }
  local_1c = local_fe8[x];
  do {
    if (local_1c == 0) {
LAB_00401ffe:
      local_28 = *(int *)(local_1f88 + (longlong)x * 8) -
                 *(int *)(local_1f88 + (longlong)(int)local_10 * 8);
      local_10._4_4_ = x;
      for (local_20 = 1; local_20 < param_2; local_20 = local_20 + 1) {
        for (local_24 = (int)local_10 + 1; local_24 <= x; local_24 = local_24 + 1) {
          local_10._4_4_ = local_10._4_4_ + 1;
          local_fe8[local_10._4_4_] = local_fe8[local_24] + (x - (int)local_10) * local_20;
          std::pair<int,int>::operator=
                    (local_1f88 + (longlong)local_10._4_4_ * 8,
                     (undefined4 *)(local_1f88 + (longlong)local_24 * 8));
          *(int *)(local_1f88 + (longlong)local_10._4_4_ * 8) =
               *(int *)(local_1f88 + (longlong)local_10._4_4_ * 8) + local_28 * local_20;
          *(int *)(param_1 + (longlong)local_10._4_4_ * 4) =
               *(int *)(param_1 + (longlong)local_fe8[local_10._4_4_] * 4) *
               *(int *)(local_1f88 + (longlong)local_10._4_4_ * 8) +
               (&iStack_1f84)[(longlong)local_10._4_4_ * 2];
        }
      }
      x = local_10._4_4_ + -2;
      return;
    }
    uVar1 = std::operator>=((int *)(local_1f88 + (longlong)x * 8),
                            (int *)(local_1f88 + (longlong)local_1c * 8));
    if ((char)uVar1 != '\0') {
      local_10 = CONCAT44(local_10._4_4_,local_1c);
      goto LAB_00401ffe;
    }
    local_1c = local_fe8[local_1c];
  } while( true );
}


