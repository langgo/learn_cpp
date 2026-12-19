fn main() {
    let mut values = [1, 2, 3, 4];
    let (left, right) = values.split_at_mut(2);
    left[0] = 10;
    right[0] = 30;
    println!("left={:?} right={:?}", left, right);
    println!("source={:?}", values);
}
