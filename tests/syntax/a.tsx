import React, { useState } from "react";
type Props = { title: string; items: string[] };
export function List({ title, items }: Props) {
  const [open, setOpen] = useState<boolean>(false);
  return (
    <section className="list" onClick={() => setOpen(!open)}>
      <h1>{title} &amp; more</h1>
      {open && items.map((x) => <Item key={x} {...{ x }}>text {x}</Item>)}
      <></>
    </section>
  );
}
const Item = (p: { x: string; children?: React.ReactNode }) => <li>{p.children}</li>;
