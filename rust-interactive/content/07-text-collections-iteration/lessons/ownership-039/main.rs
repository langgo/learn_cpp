fn main() {
    let values = [10, 20, 30, 40];
    let view = &values[1..3];
    println!("view={:?} len={} first={}", view, view.len(), view[0]);
    println!("source={:?}", values);
}
