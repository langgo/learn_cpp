fn main() {
    let text = "héllo";
    println!("byte_len={}", text.len());
    println!("mid={:?}", text.split_at_checked(2));
    println!("ok={:?}", text.split_at_checked(3));
    let plain = text.split_at(3);
    println!("plain={:?}", plain);
}
