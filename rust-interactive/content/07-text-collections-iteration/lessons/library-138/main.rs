fn main() {
    let mut buffer = vec![1u8, 2, 3, 4];
    buffer[..2].copy_from_slice(&[9, 8]);
    buffer.extend_from_slice(&[7, 6]);
    println!("{:?}", buffer);
}
