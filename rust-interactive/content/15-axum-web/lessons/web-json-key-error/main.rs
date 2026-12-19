use axum::{Json,http::StatusCode,response::IntoResponse,body::to_bytes};
use serde::Serialize;
use http_body_util::BodyExt;
use std::collections::BTreeMap;
#[derive(Eq, Ord, PartialEq, PartialOrd, Serialize)]
struct Group { station: &'static str, shift: u8 }

#[derive(Serialize)]
struct Row { station: &'static str, shift: u8, count: u32 }

async fn show_grouped_report(counts: BTreeMap<Group, u32>) {
    let legacy = Json(&counts).into_response();
    let status = legacy.status().as_u16();
    if !counts.is_empty() { let outer = (StatusCode::CREATED, Json(&counts)).into_response();let outer_status=outer.status().as_u16();let media=outer.headers()["content-type"].to_str().unwrap().to_owned();let bytes=to_bytes(outer.into_body(),1024).await.unwrap();assert!(std::str::from_utf8(&bytes).unwrap().contains("key must be a string"));println!("outer status={outer_status} text={}",media.starts_with("text/plain")); }
    if counts.is_empty() {
        let bytes = legacy.into_body().collect().await.unwrap().to_bytes();
        println!("legacy status={status} body={}", std::str::from_utf8(&bytes).unwrap());
    } else {
        let media = legacy.headers()["content-type"].to_str().unwrap();
        println!("legacy status={status} text={}", media.starts_with("text/plain"));
    }

    let rows: Vec<_> = counts.into_iter().map(|(group, count)| {
        Row { station: group.station, shift: group.shift, count }
    }).collect();
    let response = Json(rows).into_response();
    let status = response.status().as_u16();
    let bytes = response.into_body().collect().await.unwrap().to_bytes();
    println!("rows status={status} body={}", std::str::from_utf8(&bytes).unwrap());
}

#[tokio::main(flavor="current_thread")]
async fn main(){show_grouped_report(BTreeMap::new()).await;show_grouped_report(BTreeMap::from([(Group{station:"A",shift:2},7),(Group{station:"A",shift:1},3)])).await;}
