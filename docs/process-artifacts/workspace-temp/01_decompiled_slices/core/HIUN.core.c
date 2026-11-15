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
  x = local_c;
  return local_7e8;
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
  puts("Hierarchial Increase Unit Notation");
  return;
}



// minbtw(int*, int, int)

undefined8 minbtw(longlong param_1,int param_2,int param_3)

{
  int local_c;
  
  local_c = param_2;
  do {
    local_c = local_c + 1;
    if (param_3 < local_c) {
      return 1;
    }
  } while (*(int *)(param_1 + (longlong)param_2 * 4) <= *(int *)(param_1 + (longlong)local_c * 4));
  return 0;
}



// maxbtw(int*, int, int)

undefined8 maxbtw(longlong param_1,int param_2,int param_3)

{
  int local_c;
  
  local_c = param_3;
  do {
    local_c = local_c + -1;
    if (local_c < param_2) {
      return 1;
    }
  } while (*(int *)(param_1 + (longlong)local_c * 4) <= *(int *)(param_1 + (longlong)param_3 * 4));
  return 0;
}



// WARNING: Function: ___chkstk_ms replaced with injection: alloca_probe
// Ex(int*, int)

void Ex(longlong param_1,int param_2)

{
  int iVar1;
  int iVar2;
  bool bVar3;
  int iVar4;
  undefined8 uVar5;
  int local_1f78 [500];
  int local_17a8 [500];
  int local_fd8 [1003];
  int local_2c;
  uint local_28;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  undefined8 local_10;
  
  local_10 = 0x401e53;
  memset(local_fd8,0,2000);
  memset(local_17a8,0,2000);
  memset(local_1f78,0,2000);
  local_2c = 0;
  local_fd8[0] = 1;
  local_17a8[0] = 1;
  for (local_28 = 1; (int)local_28 < x; local_28 = local_28 + 1) {
    if (*(int *)(param_1 + (longlong)(int)local_28 * 4) ==
        *(int *)(param_1 + (longlong)(int)local_28 * 4 + -4) + 1) {
      local_17a8[local_2c] = local_17a8[local_2c] + 1;
    }
    else {
      local_2c = local_2c + 1;
      local_fd8[local_2c] = *(int *)(param_1 + (longlong)(int)local_28 * 4);
      local_17a8[local_2c] = 1;
      local_1f78[local_2c] = local_28;
    }
  }
  if (local_17a8[local_2c] == 1) {
    for (local_28 = local_2c; local_fd8[local_2c] <= local_fd8[(int)local_28];
        local_28 = local_28 + -1) {
    }
    local_14 = local_fd8[(int)local_28];
    local_18 = (local_fd8[local_2c] - local_fd8[(int)local_28]) + 1;
    local_1c = local_28;
    local_20 = local_fd8[local_2c] - local_fd8[(int)local_28];
  }
  else {
    local_14 = local_fd8[local_2c];
    local_20 = local_17a8[local_2c] + -1;
    local_1c = local_2c;
    local_18 = local_17a8[local_2c] + -1;
  }
  if (local_20 == 1) {
    local_28 = x - 2;
    while (*(int *)(param_1 + (longlong)x * 4 + -4) <=
           *(int *)(param_1 + (longlong)(int)local_28 * 4)) {
      local_28 = local_28 - 1;
    }
    local_10 = (ulonglong)local_28 << 0x20;
  }
  else if (local_1c == 0) {
    local_10 = 0;
  }
  else {
    local_10 = CONCAT44(local_10._4_4_,1);
    while ((int)local_10 < local_20) {
      local_28 = local_1c + -1;
LAB_0040215d:
      if ((int)local_28 < 0) goto LAB_00402304;
      if ((local_fd8[(int)local_28] < local_14) && (local_17a8[(int)local_28] <= local_18)) {
        uVar5 = minbtw(param_1,local_1f78[(int)local_28],local_1f78[local_1c]);
        if ((int)uVar5 != 1) goto LAB_00402246;
        if (local_18 <= local_17a8[(int)local_28]) {
          if (local_14 - local_fd8[(int)local_28] < local_20) {
            uVar5 = maxbtw(param_1,local_1f78[(int)local_28],local_1f78[local_18 + local_1c + -1]);
            if ((int)uVar5 == 1) goto LAB_0040223f;
          }
          goto LAB_00402246;
        }
LAB_0040223f:
        bVar3 = true;
      }
      else {
LAB_00402246:
        bVar3 = false;
      }
      if (!bVar3) {
        local_28 = local_28 + -1;
        goto LAB_0040215d;
      }
      if ((int)local_10 == 1) {
        local_24 = 1;
        while( true ) {
          uVar5 = minbtw(param_1,local_1f78[(int)(local_24 + local_28)],x + -1);
          if ((int)uVar5 != 0) break;
          local_24 = local_24 + 1;
        }
        local_10 = CONCAT44(local_1f78[(int)(local_24 + local_28)],(int)local_10);
      }
      local_14 = local_fd8[(int)local_28];
      local_18 = local_17a8[(int)local_28];
      local_1c = local_28;
LAB_00402304:
      if (local_28 == -1) {
        local_10 = 0;
        break;
      }
      local_10 = CONCAT44(local_10._4_4_,(int)local_10 + 1);
    }
  }
  iVar4 = (x + -1) - local_10._4_4_;
  iVar1 = *(int *)(param_1 + (longlong)x * 4 + -4);
  iVar2 = *(int *)(param_1 + (longlong)local_10._4_4_ * 4);
  for (local_28 = x + -1; (int)local_28 < param_2 * iVar4 + x + -1; local_28 = local_28 + 1) {
    *(int *)(param_1 + (longlong)(int)local_28 * 4) =
         (iVar1 - iVar2) + -1 + *(int *)(param_1 + (longlong)(int)(local_28 - iVar4) * 4);
  }
  return;
}


