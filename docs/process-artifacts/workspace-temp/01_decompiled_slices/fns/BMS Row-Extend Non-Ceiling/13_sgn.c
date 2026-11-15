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
