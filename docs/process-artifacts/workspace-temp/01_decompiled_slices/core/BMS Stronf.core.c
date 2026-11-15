void arout(longlong param_1,int param_2)

{
  ostream *poVar1;
  int local_c;
  
  std::operator<<((ostream *)&_ZSt4cout,'(');
  for (local_c = 0; local_c < param_2; local_c = local_c + 1) {
    if (local_c == param_2 + -1) {
      poVar1 = (ostream *)
               std::ostream::operator<<
                         ((ostream *)&_ZSt4cout,*(int *)(param_1 + (longlong)local_c * 4));
      std::operator<<(poVar1,')');
    }
    else {
      poVar1 = (ostream *)
               std::ostream::operator<<
                         ((ostream *)&_ZSt4cout,*(int *)(param_1 + (longlong)local_c * 4));
      std::operator<<(poVar1,',');
    }
  }
  return;
}



// txar(char*)

int * txar(char *param_1)

{
  int iVar1;
  size_t sVar2;
  longlong lVar3;
  int *piVar4;
  double dVar5;
  int local_78 [21];
  int local_24;
  int local_20;
  int local_1c;
  
  piVar4 = local_78;
  for (lVar3 = 10; lVar3 != 0; lVar3 = lVar3 + -1) {
    piVar4[0] = 0;
    piVar4[1] = 0;
    piVar4 = piVar4 + 2;
  }
  sVar2 = strlen(param_1);
  local_24 = (int)sVar2;
  local_1c = 0;
  for (local_20 = 0; local_20 < local_24; local_20 = local_20 + (int)dVar5) {
    iVar1 = atoi(param_1 + local_20);
    local_78[local_1c] = iVar1;
    dVar5 = std::log10<int>(local_78[local_1c] * 100 + 1);
    local_1c = local_1c + 1;
  }
  return local_78;
}



// WARNING: Function: ___chkstk_ms replaced with injection: alloca_probe
// txma(char*)

longlong * txma(char *param_1)

{
  char *pcVar1;
  size_t sVar2;
  char local_8e98 [48];
  char local_8e68 [10000];
  int local_6758 [6000];
  longlong local_998 [302];
  undefined4 local_28;
  undefined4 local_24;
  char *local_20;
  int *local_18;
  int local_10;
  int local_c;
  
  local_10 = 0x4016a9;
  local_c = 0;
  local_24 = 0;
  local_28 = 0;
  memset(local_6758,0,24000);
  local_8e98[0] = '\0';
  local_8e98[1] = '\0';
  local_8e98[2] = '\0';
  local_8e98[3] = '\0';
  local_8e98[4] = '\0';
  local_8e98[5] = '\0';
  local_8e98[6] = '\0';
  local_8e98[7] = '\0';
  local_8e98[8] = '\0';
  local_8e98[9] = '\0';
  local_8e98[10] = '\0';
  local_8e98[0xb] = '\0';
  local_8e98[0xc] = '\0';
  local_8e98[0xd] = '\0';
  local_8e98[0xe] = '\0';
  local_8e98[0xf] = '\0';
  local_8e98[0x10] = '\0';
  local_8e98[0x11] = '\0';
  local_8e98[0x12] = '\0';
  local_8e98[0x13] = '\0';
  local_8e98[0x14] = '\0';
  local_8e98[0x15] = '\0';
  local_8e98[0x16] = '\0';
  local_8e98[0x17] = '\0';
  local_8e98[0x18] = '\0';
  local_8e98[0x19] = '\0';
  local_8e98[0x1a] = '\0';
  local_8e98[0x1b] = '\0';
  local_8e98[0x1c] = '\0';
  local_8e98[0x1d] = '\0';
  local_8e98[0x1e] = '\0';
  local_8e98[0x1f] = '\0';
  local_8e98[0x20] = '\0';
  local_8e98[0x21] = '\0';
  local_8e98[0x22] = '\0';
  local_8e98[0x23] = '\0';
  local_8e98[0x24] = '\0';
  local_8e98[0x25] = '\0';
  local_8e98[0x26] = '\0';
  local_8e98[0x27] = '\0';
  strcpy(local_8e68,param_1);
  for (local_c = 0; local_c < 300; local_c = local_c + 1) {
    local_20 = strchr(local_8e68,0x28);
    local_10 = 0;
    while( true ) {
      local_20 = local_20 + 1;
      pcVar1 = strchr(local_8e68,0x29);
      if (pcVar1 <= local_20) break;
      local_8e98[local_10] = *local_20;
      local_10 = local_10 + 1;
    }
    local_18 = txar(local_8e98);
    for (local_10 = 0; local_10 < 0x14; local_10 = local_10 + 1) {
      local_6758[(longlong)local_c * 0x14 + (longlong)local_10] = *local_18;
      local_18 = local_18 + 1;
    }
    local_998[local_c] = (longlong)(local_6758 + (longlong)local_c * 0x14);
    if (x == 1) {
      sVar2 = strlen(local_8e98);
      y = (int)(sVar2 >> 1) + 1;
    }
    x = x + 1;
    for (local_10 = 0; local_10 < 0x28; local_10 = local_10 + 1) {
      local_8e98[local_10] = '\0';
    }
    pcVar1 = strchr(local_8e68,0x28);
    *pcVar1 = ',';
    pcVar1 = strchr(local_8e68,0x29);
    if (pcVar1[1] == '\0') break;
    pcVar1 = strchr(local_8e68,0x29);
    *pcVar1 = ',';
  }
  for (local_c = 0; local_c < 300; local_c = local_c + 1) {
    local_998[local_c] = (longlong)(local_6758 + (longlong)local_c * 0x14);
  }
  return local_998;
}



// maout(int**, int, int)

void maout(longlong param_1,int param_2,int param_3)

{
  int local_c;
  
  for (local_c = 0; local_c < param_2; local_c = local_c + 1) {
    arout(*(longlong *)(param_1 + (longlong)local_c * 8),param_3);
  }
  std::ostream::operator<<((ostream *)&_ZSt4cout,std::endl<>);
  return;
}



// comp(int*, int*)

undefined8 comp(longlong param_1,longlong param_2)

{
  undefined8 uVar1;
  undefined4 local_c;
  
  local_c = 0;
  while ((local_c < 300 &&
         (*(int *)(param_1 + (longlong)local_c * 4) == *(int *)(param_2 + (longlong)local_c * 4))))
  {
    local_c = local_c + 1;
  }
  if (*(int *)(param_1 + (longlong)local_c * 4) < *(int *)(param_2 + (longlong)local_c * 4)) {
    uVar1 = 0xffffffff;
  }
  else if (*(int *)(param_2 + (longlong)local_c * 4) < *(int *)(param_1 + (longlong)local_c * 4)) {
    uVar1 = 1;
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}



// max2(int, int)

int max2(int param_1,int param_2)

{
  if (param_1 < param_2) {
    param_1 = param_2;
  }
  return param_1;
}



// WARNING: Function: ___chkstk_ms replaced with injection: alloca_probe
// limit(char*)

void limit(char *param_1)

{
  int iVar1;
  ostream *this;
  longlong local_6738 [300];
  undefined4 local_5dd8 [6000];
  longlong *local_18;
  undefined4 uStack_10;
  int local_c;
  
  uStack_10 = 0x401abc;
  local_c = 0;
  memset(local_5dd8,0,24000);
  local_c = 0;
  while( true ) {
    iVar1 = atoi(param_1);
    if (iVar1 <= local_c) break;
    local_5dd8[(longlong)local_c + 0x14] = 1;
    local_c = local_c + 1;
  }
  for (local_c = 0; local_c < 300; local_c = local_c + 1) {
    local_6738[local_c] = (longlong)(local_5dd8 + (longlong)local_c * 0x14);
  }
  local_18 = local_6738;
  iVar1 = atoi(param_1);
  if (iVar1 == 0) {
    this = std::operator<<((ostream *)&_ZSt4cout,"(0)(0)");
    std::ostream::operator<<(this,std::endl<>);
  }
  else {
    iVar1 = atoi(param_1);
    maout((longlong)local_18,2,iVar1);
  }
  return;
}



// type0(char*)

void type0(char *param_1)

{
  bool bVar1;
  size_t sVar2;
  ostream *poVar3;
  longlong *plVar4;
  int local_c;
  
  sVar2 = strlen(param_1);
  if (sVar2 < 3) {
    poVar3 = std::operator<<((ostream *)&_ZSt4cout,'1');
    std::ostream::operator<<(poVar3,std::endl<>);
  }
  else {
    bVar1 = true;
    plVar4 = txma(param_1);
    for (local_c = 0; local_c < y; local_c = local_c + 1) {
      if (*(int *)((longlong)local_c * 4 + plVar4[(longlong)x + -1]) != 0) {
        bVar1 = false;
      }
    }
    if (bVar1) {
      poVar3 = std::operator<<((ostream *)&_ZSt4cout,'2');
      std::ostream::operator<<(poVar3,std::endl<>);
    }
    else {
      poVar3 = std::operator<<((ostream *)&_ZSt4cout,'3');
      std::ostream::operator<<(poVar3,std::endl<>);
    }
  }
  return;
}



// precursor(char*)

void precursor(char *param_1)

{
  longlong *plVar1;
  ostream *this;
  
  plVar1 = txma(param_1);
  if (x == 1) {
    this = std::operator<<((ostream *)&_ZSt4cout,'0');
    std::ostream::operator<<(this,std::endl<>);
  }
  else {
    maout((longlong)plVar1,x + -1,y);
  }
  return;
}



// expand(char*, char*)

void expand(char *param_1,char *param_2)

{
  int iVar1;
  longlong *plVar2;
  ostream *poVar3;
  longlong local_28;
  int local_10;
  int local_c;
  
  iVar1 = atoi(param_1);
  plVar2 = txma(param_2);
  for (local_c = 0; local_c < x; local_c = local_c + 1) {
    for (local_10 = 0; local_10 < y; local_10 = local_10 + 1) {
      *(undefined4 *)((longlong)local_10 * 4 + (longlong)local_c * 0x50 + local_28) =
           *(undefined4 *)(plVar2[local_c] + (longlong)local_10 * 4);
    }
  }
  if (iVar1 == 0) {
    maout((longlong)plVar2,x + -1,y);
  }
  else {
    Ex(local_28,iVar1);
    for (local_c = 0; local_c < x; local_c = local_c + 1) {
      std::operator<<((ostream *)&_ZSt4cout,'(');
      for (local_10 = 0; local_10 < y; local_10 = local_10 + 1) {
        if (local_10 == y + -1) {
          poVar3 = (ostream *)
                   std::ostream::operator<<
                             ((ostream *)&_ZSt4cout,
                              *(int *)((longlong)local_10 * 4 + (longlong)local_c * 0x50 + local_28)
                             );
          std::operator<<(poVar3,')');
        }
        else {
          poVar3 = (ostream *)
                   std::ostream::operator<<
                             ((ostream *)&_ZSt4cout,
                              *(int *)((longlong)local_10 * 4 + (longlong)local_c * 0x50 + local_28)
                             );
          std::operator<<(poVar3,',');
        }
      }
    }
    std::ostream::operator<<((ostream *)&_ZSt4cout,std::endl<>);
  }
  return;
}



// WARNING: Function: ___chkstk_ms replaced with injection: alloca_probe
// compare0(char*, char*)

void compare0(char *param_1,char *param_2)

{
  bool bVar1;
  int iVar2;
  size_t sVar3;
  ostream *poVar4;
  undefined8 uVar5;
  undefined4 local_5de8 [6000];
  int local_28;
  int local_24;
  longlong *local_20;
  int local_18;
  int local_14;
  undefined4 *local_10;
  
  local_10 = (undefined4 *)0x401f3f;
  sVar3 = strlen(param_2);
  if (sVar3 < 3) {
    poVar4 = std::operator<<((ostream *)&_ZSt4cout,'1');
    std::ostream::operator<<(poVar4,std::endl<>);
  }
  else {
    sVar3 = strlen(param_1);
    if (2 < sVar3) {
      memset(local_5de8,0,24000);
      local_20 = txma(param_1);
      for (local_14 = 0; local_14 < 300; local_14 = local_14 + 1) {
        for (local_18 = 0; local_18 < 0x14; local_18 = local_18 + 1) {
          local_5de8[(longlong)local_14 * 0x14 + (longlong)local_18] =
               *(undefined4 *)((longlong)local_18 * 4 + local_20[local_14]);
        }
      }
      local_24 = x;
      x = 0;
      local_20 = txma(param_2);
      local_14 = 0;
      local_10 = local_5de8;
      while( true ) {
        uVar5 = comp(local_20[local_14],(longlong)local_10);
        if (((int)uVar5 == 0) && (iVar2 = max2(x,local_24), local_14 < iVar2)) {
          bVar1 = true;
        }
        else {
          bVar1 = false;
        }
        if (!bVar1) break;
        local_14 = local_14 + 1;
        local_10 = local_5de8 + (longlong)local_14 * 0x14;
      }
      uVar5 = comp(local_20[local_14],(longlong)local_10);
      local_28 = (int)uVar5;
      if ((local_28 != -1) && ((local_28 != 0 || (local_24 < x)))) {
        poVar4 = std::operator<<((ostream *)&_ZSt4cout,'2');
        std::ostream::operator<<(poVar4,std::endl<>);
        return;
      }
      poVar4 = std::operator<<((ostream *)&_ZSt4cout,'1');
      std::ostream::operator<<(poVar4,std::endl<>);
      return;
    }
    poVar4 = std::operator<<((ostream *)&_ZSt4cout,'2');
    std::ostream::operator<<(poVar4,std::endl<>);
  }
  return;
}



// WARNING: Function: ___chkstk_ms replaced with injection: alloca_probe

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
  
  uStack_18 = 0x402200;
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

void name0(void)

{
  puts("Stronf Bashicu Matrix");
  return;
}



// sgn(int)

undefined8 sgn(int param_1)

{
  undefined8 uVar1;
  
  if (param_1 < 1) {
    if (param_1 == 0) {
      uVar1 = 0;
    }
    else {
      uVar1 = 0xffffffff;
    }
  }
  else {
    uVar1 = 1;
  }
  return uVar1;
}



// par(int*, int)

int * par(int *param_1,int param_2)

{
  int iVar1;
  int *piVar2;
  int local_4c8 [301];
  int local_14;
  int local_10;
  int local_c;
  
  piVar2 = param_1;
  if (param_2 == (param_2 / 0x14) * 0x14) {
    while (p = piVar2, *param_1 <= *p) {
      piVar2 = p + -0x14;
    }
  }
  else {
    memset(local_4c8,0,0x4b0);
    local_c = 0;
    p = param_1;
    while ((iVar1 = local_c, param_1 + -(longlong)param_2 < p && (p[-1] != 0))) {
      piVar2 = par(p + -1,param_2 + (int)((longlong)p - (longlong)param_1 >> 2) + -1);
      p = piVar2 + 1;
      local_c = local_c + 1;
      local_4c8[local_c] =
           (int)((((longlong)p - (longlong)param_1 >> 2) + (longlong)param_2) / 0x14);
    }
    local_14 = local_c;
    local_10 = 0;
    for (p = param_1; param_1 + -(longlong)param_2 < p; p = p + -0x14) {
      if (*p < *param_1) {
        for (local_c = iVar1; -1 < local_c; local_c = local_c + -1) {
          if ((((longlong)p - (longlong)param_1 >> 2) + (longlong)param_2) / 0x14 ==
              (longlong)local_4c8[local_c]) {
            local_10 = 1;
            break;
          }
        }
      }
      if (local_10 == 1) {
        return p;
      }
    }
  }
  return p;
}



// asmt(int*, int, int)

undefined8 asmt(int *param_1,int param_2,int param_3)

{
  longlong lVar1;
  int local_4c8 [301];
  int local_14;
  int *local_10;
  
  memset(local_4c8,0,0x4b0);
  if (*param_1 != 0) {
    local_10 = param_1;
    local_14 = 0;
    while ((param_1 + -(longlong)param_3 < local_10 && (*local_10 != 0))) {
      local_10 = par(local_10,param_3 + (int)((longlong)local_10 - (longlong)param_1 >> 2));
      local_4c8[local_14] =
           (int)((((longlong)local_10 - (longlong)param_1 >> 2) + (longlong)param_3) / 0x14);
      if ((*local_10 == 0) &&
         (lVar1 = (((longlong)local_10 - (longlong)param_1 >> 2) + (longlong)param_3) / 0x14,
         lVar1 != param_2 && -1 < lVar1 - param_2)) {
        return 0;
      }
      local_14 = local_14 + 1;
    }
    for (local_14 = local_14 + 1; -1 < local_14; local_14 = local_14 + -1) {
      if (param_2 == local_4c8[local_14]) {
        return 1;
      }
    }
  }
  return 0;
}



// Ex(int (*) [20], int)

void Ex(longlong param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  undefined8 uVar4;
  longlong lVar5;
  int local_98 [22];
  int local_40;
  int local_3c;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  
  piVar3 = local_98;
  for (lVar5 = 10; lVar5 != 0; lVar5 = lVar5 + -1) {
    piVar3[0] = 0;
    piVar3[1] = 0;
    piVar3 = piVar3 + 2;
  }
  for (local_30 = 1; local_30 < x; local_30 = local_30 + 1) {
    for (local_34 = 0; local_34 < y; local_34 = local_34 + 1) {
      if (*(int *)(param_1 + (longlong)local_30 * 0x50) != 0) {
        iVar2 = *(int *)((longlong)local_30 * 0x50 + param_1 + (longlong)local_34 * 4);
        piVar3 = par((int *)(param_1 + (longlong)local_30 * 0x50),
                     (int)((longlong)local_30 * 0x50 >> 2));
        iVar2 = max2(iVar2 - *(int *)((((longlong)piVar3 - param_1 >> 2) / 0x14) * 0x50 + param_1 +
                                     (longlong)local_34 * 4),0);
        *(int *)(&ac + ((longlong)local_30 * 0x14 + (longlong)local_34) * 4) = iVar2;
      }
    }
  }
  local_2c = 0;
  while (*(int *)((longlong)x * 0x50 + -0x50 + param_1 + (longlong)local_2c * 4) != 0) {
    local_2c = local_2c + 1;
  }
  local_2c = local_2c + -1;
  *(int *)(&ac + ((longlong)(x + -1) * 0x14 + (longlong)local_2c) * 4) =
       *(int *)(&ac + ((longlong)(x + -1) * 0x14 + (longlong)local_2c) * 4) + -1;
  piVar3 = par((int *)((longlong)local_2c * 4 + (longlong)x * 0x50 + -0x50 + param_1),
               (int)((longlong)local_2c * 4 + (longlong)x * 0x50 + -0x50 >> 2));
  local_3c = (int)(((longlong)piVar3 - param_1 >> 2) / 0x14);
  for (local_38 = local_2c;
      (*(int *)((longlong)local_3c * 0x50 + param_1 + (longlong)local_38 * 4) <
       *(int *)((longlong)x * 0x50 + -0x50 + param_1 + (longlong)local_2c * 4) && (-1 < local_38));
      local_38 = local_38 + -1) {
  }
  local_38 = local_38 + 1;
  for (local_34 = 0; local_34 < local_2c; local_34 = local_34 + 1) {
    local_98[local_34] =
         *(int *)((longlong)x * 0x50 + -0x50 + param_1 + (longlong)local_34 * 4) -
         *(int *)((longlong)local_3c * 0x50 + param_1 + (longlong)local_34 * 4);
  }
  local_40 = (x + -1) - local_3c;
  if ((x == 2) && (y != 1)) {
    y = y + -1;
  }
  *(int *)((longlong)x * 0x50 + -0x50 + param_1 + (longlong)local_2c * 4) =
       *(int *)((longlong)x * 0x50 + -0x50 + param_1 + (longlong)local_2c * 4) + -1;
  local_34 = local_2c;
  while (local_34 = local_34 + 1, local_34 < y) {
    *(undefined4 *)((longlong)x * 0x50 + -0x50 + param_1 + (longlong)local_34 * 4) =
         *(undefined4 *)((longlong)local_3c * 0x50 + param_1 + (longlong)local_34 * 4);
  }
  for (local_30 = x; local_30 <= param_2 * local_40 + x; local_30 = local_30 + 1) {
    for (local_34 = 0; local_34 < y; local_34 = local_34 + 1) {
      if (local_2c == local_38) {
        iVar2 = *(int *)((longlong)(local_30 - local_40) * 0x50 + param_1 + (longlong)local_34 * 4);
        iVar1 = local_98[local_34];
        uVar4 = asmt((int *)((longlong)local_34 * 4 +
                            (longlong)(local_30 - local_40) * 0x50 + param_1),local_3c,
                     (int)((longlong)local_34 * 4 + (longlong)(local_30 - local_40) * 0x50 >> 2));
        *(int *)((longlong)local_30 * 0x50 + param_1 + (longlong)local_34 * 4) =
             iVar1 * (int)uVar4 + iVar2;
      }
      else {
        *(int *)((longlong)local_30 * 0x50 + param_1 + (longlong)local_34 * 4) =
             *(int *)(&ac + ((longlong)(local_30 - local_40) * 0x14 + (longlong)local_34) * 4) +
             *(int *)((longlong)local_30 * 0x50 + -0x50 + param_1 + (longlong)local_34 * 4);
        *(undefined4 *)(&ac + ((longlong)local_30 * 0x14 + (longlong)local_34) * 4) =
             *(undefined4 *)
              (&ac + ((longlong)(local_30 - local_40) * 0x14 + (longlong)local_34) * 4);
      }
    }
  }
  x = param_2 * local_40 + x + -1;
  return;
}


