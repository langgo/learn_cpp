fn main() {
    let point = (3i32, 4i32);
    let (x, y) = point;
    println!("x={x} y={y}");

    let single = (7u8,);
    let (count,) = single;
    let whole = single;
    println!("count={count} whole={whole:?}");
}
