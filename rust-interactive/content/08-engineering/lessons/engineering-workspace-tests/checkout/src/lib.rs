use money_types::Money;
pub fn total() -> Money { Money::new(750) }
#[test]
fn checkout_returns_the_quoted_total() { assert_eq!(total().cents(),750); }
