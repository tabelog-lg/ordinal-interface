/**
 * Parented Predecessor Sequence 2 —— precpr 版（第三批 exe.c，2026-11-15）
 *
 * 与 pps2.ts 唯一差别在 Ex() 的步骤 1：旧版「末元素与其父之间只要出现同值
 * 就回落到父值」，本版要求同值 **且** precpr(&a[p], &a[i], L) != 1
 * （i 侧后缀不小于 p 侧后缀）才回落。原程序里对应 goto LAB_00401f27 的分支。
 *
 * 其余（步骤 2 的 -1 降级、步骤 3 的按段复制、协议外壳）逐字相同。
 * exe 的 name0() 打印 "Parented Predecessor Sequence 2"（与旧版同名），
 * 这里加后缀以便在记号列表里区分。
 */
import { SeqNotation } from './core/notation';
import { DecMode, ppsEx } from './core/seq';

export class Pps2Precpr extends SeqNotation {
  override readonly name = 'Parented Predecessor Sequence 2 (precpr)';
  protected override bias = 1;
  protected override ex(a: number[], n: number): void {
    ppsEx(a, n, this.x, DecMode.DEC_MINUS1, false, { precprMode: true });
  }
}

export const pps2Precpr = new Pps2Precpr();
export default pps2Precpr;
