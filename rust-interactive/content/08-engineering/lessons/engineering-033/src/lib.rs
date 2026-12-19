pub fn length(text: &str) -> usize { text.len() }
#[cfg(test)]
mod tests {
    #[test]
    fn internal_length() { assert_eq!(super::length(sample_inputs::short_word()), 2); }
}
