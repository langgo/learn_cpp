fn main() {
    let mut buffer = [1_u8, 2, 3, 4, 5];
    buffer.copy_within(0..3, 2);
    println!("overlap={buffer:?}");
    let mut moved = [1_u8, 2, 3, 4, 5];
    moved.copy_within(1..4, 0);
    println!("left={moved:?}");
    let mut same = [1_u8, 2, 3, 4, 5];
    same.copy_within(1..4, 1);
    println!("same={same:?}");
}
