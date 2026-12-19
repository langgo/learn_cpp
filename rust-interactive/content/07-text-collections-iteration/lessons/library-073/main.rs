fn main() {
    let mut values = [1, 2, 3, 4];
    values.rotate_left(1);
    println!("left={values:?}");
    values.rotate_right(1);
    println!("restored={values:?}");
    let length = values.len();
    values.rotate_left(length);
    println!("full_turn={values:?}");
}
