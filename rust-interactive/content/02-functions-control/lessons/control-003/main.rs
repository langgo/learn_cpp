fn advance(mut position: i32) {
    position += 1;
    println!("inside={}", position);
}

fn main() {
    let position = 10;
    advance(position);
    println!("outside={}", position);
}
