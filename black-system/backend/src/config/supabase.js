// src/config/supabase.js
const { createClient } = require('@supabase/supabase-js');

const supabaseUrl = 'https://igaeodlnuqyxtumyftpk.supabase.co'
const supabaseKey = 'sb_publishable_gyZ2QtKf-u4lAo2Z2N9LmQ_mSIMZj2_'

const supabase = createClient(supabaseUrl, supabaseKey);

module.exports = supabase;