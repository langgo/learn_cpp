pub fn total(values: &[u32]) -> u32 {
    values.iter().sum()
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn checks_total() {
        assert_eq!(total(&[2, 3]), 5);
    }

    #[test]
    #[ignore]
    fn manual_empty() {
        assert_eq!(total(&[]), 0);
    }
}
