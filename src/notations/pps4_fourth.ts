/**
 * fourth weak Parented Predecessor Sequence 4 —— 全新变体（第三批 exe.c）
 *
 * 这一批里唯一一个之前没出现过的记号（name0 打印
 * "fourth weak Parented Predecessor Sequence 4"）。规则是 PPS4 家族的
 * 又一套组合：
 *
 *  步骤 1：标准（链上有同值就回落到父值）
 *  步骤 2：降级扫描条件 a[c] == a[p]、下界 0、回退判断在循环外。
 *          「下界 0 / 回退循环外」这个骨架与 11/7 的 V11 宽扫描版相同，
 *          但 V11 用 <= 且已被确认为错误代码、整体删除；本记号用 ==。
 *  步骤 3：提升点分三段——
 *            末元素未降级（a[x-1]==a[p]）-> 直接复制 a[i]
 *            第一段(c==0)且已降级      -> 写回 **原末元素值 v**
 *            其余段且已降级            -> a[i] + L
 *
 * 与已删除的 V11 宽扫描版的差别在步骤 2 的 == / <= 和步骤 3 的第一段；
 * 与 second/third 的差别在降级扫描的下界与第一段。
 * 见 docs/pps4-history.md。
 */
import { SeqNotation } from './core/notation';
import { DecMode, ppsEx } from './core/seq';

export class Pps4Fourth extends SeqNotation {
  override readonly name = 'fourth weak Parented Predecessor Sequence 4';
  protected override bias = 1;
  protected override ex(a: number[], n: number): void {
    ppsEx(a, n, this.x, DecMode.DEC_SCAN_EQ_WIDE, false, { fourthMode: true });
  }
}

export const pps4Fourth = new Pps4Fourth();
export default pps4Fourth;
