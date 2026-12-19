fn main() {
    let values = [1, 2, 2, 4];
    let boundary = values.partition_point(|value| *value < 3);
    println!("boundary={boundary}");
    println!("prefix={:?}, suffix={:?}", &values[..boundary], &values[boundary..]);
    let empty: [i32; 0] = [];
    println!("empty={}", empty.partition_point(|value| *value < 3));
}
