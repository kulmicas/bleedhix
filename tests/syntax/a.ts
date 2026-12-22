interface User<T = string> { readonly id: T; name?: string; tags: string[] }
type Pick2<T, K extends keyof T> = { [P in K]: T[P] };
export abstract class Store<T extends User> {
  private items = new Map<string, T>();
  constructor(protected readonly name: string) {}
  get size(): number { return this.items.size }
  async load(url: string): Promise<T | undefined> {
    const r = await fetch(`${url}/${this.name}?n=${1 + 2}`);
    return r.ok ? ((await r.json()) as T) : undefined;
  }
}
const re = /a[/]b+/gi, half = 10 / 2 / 5;
export default function each<T>(xs: T[], f: (x: T, i: number) => void): void {
  for (let i = 0; i < xs.length; i++) f(xs[i]!, i)
}
