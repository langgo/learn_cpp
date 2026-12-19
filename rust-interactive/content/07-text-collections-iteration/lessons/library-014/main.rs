fn main() {
    let text = "İ";
    let lower = text.to_lowercase();
    println!("source_bytes={}, lower_bytes={}", text.len(), lower.len());
    println!("source_scalars={}, lower_scalars={}", text.chars().count(), lower.chars().count());
    for scalar in lower.chars() {
        println!("U+{:04X}", scalar as u32);
    }
    println!("ascii={}", text.to_ascii_lowercase());
    println!("upper={}", "hi".to_uppercase());
}
