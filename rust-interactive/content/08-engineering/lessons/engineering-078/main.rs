#[cfg(test)]
#[derive(PartialEq, Debug)]
enum Stage { Ready, Blocked }
fn main() {}
#[cfg(test)]
mod tests {
    use super::Stage;
    #[test]
    fn equal_stage() {
        assert_eq!(Stage::Ready, Stage::Ready);
        assert!(Stage::Ready != Stage::Blocked);
    }
}
