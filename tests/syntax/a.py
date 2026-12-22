from __future__ import annotations
import os, sys as system

@decorator(x=1)
async def f(a: int, /, *args, b: str = "x", **kw) -> list[int]:
    """Doc
    string."""
    if (n := len(args)) > 1 and not kw:
        return [i ** 2 for i in args if i % 2]
    elif a:
        pass
    else:
        raise ValueError(f"bad {a!r:>{n}} {b + 'y'}") from None

    async with open(b) as g, h():
        yield lambda *z: (z, {**kw, "k": {1, 2}})

class C(metaclass=M):
    x: int = 0

    def go(self):
        try:
            match self.x:
                case [1, *rest] | {"k": rest}: print(rest)
                case _: return
        except (OSError, ValueError) as e:
            del e
        finally:
            self.x += 1 if self.x else r'\d'
