fn double(n: u32) -> u32 { n * 2 }
fn main() { println!("binary helper={}", double(3)); }
#[cfg(test)]
mod tests {
    use super::double;
    #[test]
    fn private_helper() { assert_eq!(double(3), 6); }
}
