fn main() {}
#[cfg(test)]
mod tests {
    #[test]
    fn accepts_count() { assert_eq!("7".parse::<u16>().unwrap(), 7); }
}
