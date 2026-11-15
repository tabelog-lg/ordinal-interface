void Ex(longlong param_1,int param_2)

{
  int iVar1;
  bool bVar2;
  int iVar3;
  int iVar4;
  longlong lVar5;
  undefined8 *puVar6;
  undefined8 local_88 [12];
  int local_24;
  int local_20;
  int local_1c;
  
  puVar6 = local_88;
  for (lVar5 = 10; lVar5 != 0; lVar5 = lVar5 + -1) {
    *puVar6 = 0;
    puVar6 = puVar6 + 1;
  }
  bVar2 = true;
  for (local_20 = 0; local_20 < x; local_20 = local_20 + 1) {
    for (local_24 = 0; local_24 < y; local_24 = local_24 + 1) {
      *(undefined4 *)(&ac + ((longlong)local_20 * 0x14 + (longlong)local_24) * 4) =
           *(undefined4 *)((longlong)local_20 * 0x50 + param_1 + (longlong)local_24 * 4);
    }
  }
  local_1c = 0;
  while (*(int *)((longlong)x * 0x50 + -0x50 + param_1 + (longlong)local_1c * 4) != 0) {
    local_1c = local_1c + 1;
  }
  iVar1 = local_1c + -1;
  iVar3 = *(int *)((longlong)x * 0x50 + -0x50 + param_1 + (longlong)iVar1 * 4) + -1;
  iVar4 = (x + -1) - iVar3;
  if ((x == 2) && (y != 1)) {
    y = y + -1;
  }
  if (iVar1 < 1) {
    for (local_24 = x + -2; iVar3 < local_24; local_24 = local_24 + -1) {
      if (*(int *)((longlong)local_24 * 0x50 + param_1 + (longlong)iVar1 * 4) ==
          *(int *)((longlong)iVar3 * 0x50 + param_1 + (longlong)iVar1 * 4)) {
        bVar2 = false;
      }
    }
  }
  else {
    for (local_20 = *(int *)((longlong)x * 0x50 + -0x50 + param_1 + (longlong)(local_1c + -2) * 4);
        local_20 = local_20 + -1, iVar3 < local_20;
        local_20 = *(int *)((longlong)local_20 * 0x50 + param_1 + (longlong)(local_1c + -2) * 4)) {
      if (*(int *)((longlong)local_20 * 0x50 + param_1 + (longlong)iVar1 * 4) ==
          *(int *)((longlong)iVar3 * 0x50 + param_1 + (longlong)iVar1 * 4)) {
        bVar2 = false;
      }
    }
  }
  if (bVar2) {
    *(int *)((longlong)x * 0x50 + -0x50 + param_1 + (longlong)iVar1 * 4) =
         *(int *)((longlong)x * 0x50 + -0x50 + param_1 + (longlong)iVar1 * 4) + -1;
  }
  else {
    *(undefined4 *)((longlong)x * 0x50 + -0x50 + param_1 + (longlong)iVar1 * 4) =
         *(undefined4 *)((longlong)iVar3 * 0x50 + param_1 + (longlong)iVar1 * 4);
  }
  local_24 = local_1c;
  while (*(int *)((longlong)iVar3 * 0x50 + param_1 + (longlong)local_24 * 4) != 0) {
    *(int *)((longlong)x * 0x50 + -0x50 + param_1 + (longlong)local_24 * 4) =
         (*(int *)((longlong)iVar3 * 0x50 + param_1 + (longlong)local_24 * 4) +
         *(int *)((longlong)x * 0x50 + -0x50 + param_1 + (longlong)iVar1 * 4)) -
         *(int *)((longlong)iVar3 * 0x50 + param_1 + (longlong)iVar1 * 4);
    local_24 = local_24 + 1;
  }
  for (local_20 = x; local_20 <= param_2 * iVar4 + x; local_20 = local_20 + 1) {
    if (((local_20 - iVar3) / iVar4) * iVar4 == local_20 - iVar3) {
      for (local_24 = 0; local_24 < y; local_24 = local_24 + 1) {
        if ((local_24 < iVar1) ||
           ((*(int *)((longlong)iVar3 * 0x50 + param_1 + (longlong)iVar1 * 4) <
             *(int *)((longlong)x * 0x50 + -0x50 + param_1 + (longlong)iVar1 * 4) &&
            (local_24 == iVar1)))) {
          *(int *)((longlong)local_20 * 0x50 + param_1 + (longlong)local_24 * 4) =
               *(int *)((longlong)(local_20 - iVar4) * 0x50 + param_1 + (longlong)local_24 * 4) +
               iVar4;
        }
        else {
          *(undefined4 *)((longlong)local_20 * 0x50 + param_1 + (longlong)local_24 * 4) =
               *(undefined4 *)
                ((longlong)(local_20 - iVar4) * 0x50 + param_1 + (longlong)local_24 * 4);
        }
      }
    }
    else {
      for (local_24 = 0; local_24 < y; local_24 = local_24 + 1) {
        if (iVar3 < *(int *)((longlong)(local_20 - iVar4) * 0x50 + param_1 + (longlong)local_24 * 4)
           ) {
          *(int *)((longlong)local_20 * 0x50 + param_1 + (longlong)local_24 * 4) =
               *(int *)((longlong)(local_20 - iVar4) * 0x50 + param_1 + (longlong)local_24 * 4) +
               iVar4;
        }
        else {
          *(undefined4 *)((longlong)local_20 * 0x50 + param_1 + (longlong)local_24 * 4) =
               *(undefined4 *)
                ((longlong)(local_20 - iVar4) * 0x50 + param_1 + (longlong)local_24 * 4);
        }
      }
    }
  }
  x = param_2 * iVar4 + x + -1;
  return;
}
