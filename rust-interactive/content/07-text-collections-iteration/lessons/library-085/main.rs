use std::{cmp::Ordering, collections::BTreeSet};

#[derive(Eq)]
struct Ticket(u32, &'static str);

impl PartialEq for Ticket {
    fn eq(&self, other: &Self) -> bool { self.0 == other.0 }
}

impl Ord for Ticket {
    fn cmp(&self, other: &Self) -> Ordering { self.0.cmp(&other.0) }
}

impl PartialOrd for Ticket {
    fn partial_cmp(&self, other: &Self) -> Option<Ordering> { Some(self.cmp(other)) }
}

fn main() {
    let mut enabled = BTreeSet::from(["beta", "alpha", "gamma"]);
    let blocked = BTreeSet::from(["beta", "delta"]);
    let allowed: Vec<_> = enabled.difference(&blocked).copied().collect();
    println!("allowed={allowed:?} enabled={}", enabled.len());
    println!("removed={}", enabled.remove("beta"));
    println!("remaining={enabled:?}");

    let previous = BTreeSet::from([Ticket(1, "old-1"), Ticket(3, "old-3")]);
    let current = BTreeSet::from([Ticket(1, "new-1"), Ticket(4, "new-4")]);
    let retained: Vec<_> = current.iter().filter(|ticket| previous.contains(*ticket))
        .map(|ticket| (ticket.0, ticket.1)).collect();
    println!("retained={retained:?}");
}
