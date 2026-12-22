"use strict"
const a = { b: 1, "c-d": [1, 2, ...[3]], get e() { return 1 }, async *f() { yield 1 } }
class B extends Array { static #n = 0; static next() { return ++B.#n } }
let s = `x ${a.b ? `y ${a["c-d"][0]}` : 'z'}`
label: for (const k of Object.keys(a)) { if (k == 'e') continue label; else break }
const v = <div id="x">{s}</div>
let i = 0
i++
;[1, 2].forEach(n => { i += n / 2 })
try { throw new Error(/x\/y/.source) } catch { i = i ?? 0 } finally { i ||= 1 }
