fn main() {
    let values = [3_i32, 4, 5];
    let mut copied = values;
    copied[0] = 9;
    println!("original={:?} copied={:?}", values, copied);
}
