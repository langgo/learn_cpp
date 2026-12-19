pub fn value() -> i32 { 3 }
#[cfg(test)]
pub fn test_value() -> i32 { 9 }
#[cfg(test)]
mod tests {
    use super::value;
    #[test]
    fn reads_value() { assert_eq!(value(), 3); }
}
