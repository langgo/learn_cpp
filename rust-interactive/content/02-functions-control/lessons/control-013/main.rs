fn main() {
    let compact = true;
    let width = if compact {
        20
    } else {
        80
    };
    println!("width={}", width);
}
