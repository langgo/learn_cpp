fn checked_total(unit: u32, count: u32) -> Option<u32> { unit.checked_mul(count) }
fn main() {}
#[cfg(test)]
mod tests {
    use super::checked_total;
    fn fixture() -> (u32, u32) { (3, 4) }
    #[test]
    fn total() {
        let input = fixture();
        assert_eq!(checked_total(input.0, input.1), Some(12));
    }
}
