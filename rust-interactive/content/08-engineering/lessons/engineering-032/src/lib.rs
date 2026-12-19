fn normalize(value: i32) -> i32 { value.abs() }
pub fn public_value() -> i32 { normalize(-3) }
#[cfg(test)]
mod tests {
    #[test]
    fn private_helper() { assert_eq!(super::normalize(-5), 5); }

    #[test]
    fn private_helper_zero() { assert_eq!(super::normalize(0), 0); }
}

#[cfg(test)]
mod other_tests {
    #[test]
    fn private_helper() { assert_eq!(super::normalize(-2), 2); }
}
