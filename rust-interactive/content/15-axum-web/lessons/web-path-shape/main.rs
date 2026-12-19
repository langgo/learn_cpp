use axum::{Router,body::{Body,to_bytes},extract::Path,http::Request,routing::get};
use tower::ServiceExt;
use serde::Deserialize;
async fn ordered(Path((team, id)): Path<(String, u16)>) -> String { format!("{team}/{id}") }
async fn label(Path(label): Path<String>) -> String { label }

#[derive(Deserialize)]
struct JobPath {
    team: String,
    id: u16,
}

async fn by_name(Path(JobPath { team, id }): Path<JobPath>) -> String { format!("{team}/{id}") }

#[tokio::main(flavor="current_thread")]
async fn main(){let app=Router::new().route("/tuple/{team}/{id}",get(ordered)).route("/reversed/{id}/{team}",get(ordered)).route("/named/{id}/{team}",get(by_name)).route("/labels/{label}",get(label)).route("/files/{*path}",get(label));
for path in ["/tuple/ops/7","/reversed/7/ops","/named/7/ops","/named/nope/ops","/labels/ops%2Fwest","/labels/ops/west","/labels/%FF","/files","/files/","/files/latest.csv","/files/quarter/report.csv"]{let r=app.clone().oneshot(Request::get(path).body(Body::empty()).unwrap()).await.unwrap();let status=r.status();println!("{path} {}",status.as_u16());if status.is_success(){let bytes=to_bytes(r.into_body(),64).await.unwrap();println!("{}",std::str::from_utf8(&bytes).unwrap());}}}
