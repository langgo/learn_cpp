/// A deterministic count.
/// ```
/// assert_eq!(lesson::count(), 7);
/// ```
pub fn count() -> u32 { 7 }
#[cfg(test)]
mod tests {
    #[test]
    fn unit_count() { println!("UNIT_MARKER"); assert_eq!(super::count(), 7); }
}
