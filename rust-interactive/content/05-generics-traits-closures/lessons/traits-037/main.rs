struct Coordinate { row: u32, column: u32 }
impl std::fmt::Display for Coordinate {
    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {
        write!(f, "{}:{}", self.row, self.column)
    }
}
fn main() { let position = Coordinate { row: 3, column: 8 }; println!("{position}"); }
