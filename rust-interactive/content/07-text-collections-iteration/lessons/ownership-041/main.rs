fn main() {
    let mut values = [1, 2, 3, 4];
    let view = &mut values[1..3];
    view[1] = 90;
    println!("view={:?}", view);
    println!("source={:?}", values);
}
