fn read() -> u32 {
    println!("read called");
    7
}

fn main() {
    let a = dbg!(read());
    let b = dbg!(a + 1, a * 2);
    let c = dbg!(1 + dbg!(2));
    println!("a = {a} b = {b:?} c = {c}");
}
