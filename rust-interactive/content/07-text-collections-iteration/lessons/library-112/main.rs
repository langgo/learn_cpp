use std::collections::HashSet;

#[derive(Debug, Clone)]
struct Member {
    id: u16,
    note: &'static str,
}

impl PartialEq for Member {
    fn eq(&self, other: &Self) -> bool { self.id == other.id }
}

impl Eq for Member {}

impl std::hash::Hash for Member {
    fn hash<H: std::hash::Hasher>(&self, state: &mut H) {
        self.id.hash(state);
    }
}

fn main() {
    let left = HashSet::from([Member { id: 1, note: "left-1" }, Member { id: 2, note: "left-2" }]);
    let right = HashSet::from([Member { id: 2, note: "right-2" }, Member { id: 3, note: "right-3" }]);
    let shared: Vec<&Member> = left.intersection(&right).collect();
    println!("common={} valid_note={}", shared.len(), shared.iter().all(|m| m.note == "left-2" || m.note == "right-2"));
    let mut chosen: Vec<u16> = left.iter().filter(|m| right.contains(*m)).map(|m| m.id).collect();
    chosen.sort();
    println!("chosen={chosen:?}");
    let mut notes: Vec<&str> = left.iter().filter(|m| right.contains(*m)).map(|m| m.note).collect();
    notes.sort();
    println!("notes={notes:?}");
}
